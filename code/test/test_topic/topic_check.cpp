#include "code/client/client.hpp"
#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

bool waitCount(const std::atomic<int>& count, int expected)
{
    for (int i = 0; i < 100; ++i)
    {
        if (count.load() >= expected)
            return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    return false;
}

int main()
{
    RPC::client::TopicClient a("127.0.0.1", 7000);
    RPC::client::TopicClient b("127.0.0.1", 7000);
    RPC::client::TopicClient publisher("127.0.0.1", 7000);

    std::atomic<int> countA{0};
    std::atomic<int> countB{0};
    const std::string topic = "topic_cancel_remove_check";

    if (!publisher.createTopic(topic))
        return 1;

    if (!a.subscribe(topic,
        [&](const std::string&, const std::string& msg)
        {
            if (msg == "first" || msg == "second")
                ++countA;
        }))
        return 1;

    if (!b.subscribe(topic,
        [&](const std::string&, const std::string& msg)
        {
            if (msg == "first" || msg == "second")
                ++countB;
        }))
        return 1;

    // 第一条消息：A、B 都应该收到
    if (!publisher.publish(topic, "first"))
        return 1;

    if (!waitCount(countA, 1) || !waitCount(countB, 1))
    {
        std::cerr << "FAIL: first broadcast" << std::endl;
        return 1;
    }
    std::cout << "PASS: first broadcast" << std::endl;

    // A 取消订阅，第二条消息只有 B 应该收到
    if (!a.cancel(topic))
    {
        std::cerr << "FAIL: cancel" << std::endl;
        return 1;
    }

    if (!publisher.publish(topic, "second"))
        return 1;

    if (!waitCount(countB, 2))
    {
        std::cerr << "FAIL: remaining subscriber" << std::endl;
        return 1;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    if (countA.load() != 1 || countB.load() != 2)
    {
        std::cerr << "FAIL: message counts" << std::endl;
        return 1;
    }
    std::cout << "PASS: cancel subscription" << std::endl;

    // 删除主题后，再发布应该失败
    if (!publisher.removeTopic(topic))
    {
        std::cerr << "FAIL: remove topic" << std::endl;
        return 1;
    }

    if (publisher.publish(topic, "after_remove"))
    {
        std::cerr << "FAIL: publish to removed topic succeeded" << std::endl;
        return 1;
    }
    std::cout << "PASS: removed topic rejects publish" << std::endl;

    a.shutdown();
    b.shutdown();
    publisher.shutdown();
    return 0;
}
