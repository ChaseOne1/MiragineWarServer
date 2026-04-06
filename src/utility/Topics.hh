#pragma once

namespace utility {
using TopicsSubscriberID_t = std::uint32_t;
template <typename Topic, typename Callback = std::function<void()>>
class Topics
{
private:
    struct Subscriber
    {
        Callback m_callback;
        TopicsSubscriberID_t m_id;
    };

private:
    std::unordered_map<Topic, std::vector<Subscriber>> m_topics;
    TopicsSubscriberID_t m_current_id = 0u;

public:
    template <typename... Args>
    void Publish(Topic topic, Args&&... args)
    {
        auto subscribers = m_topics.find(topic);
        if (subscribers == m_topics.end()) return;

        for (auto iter = subscribers->second.begin(); iter != subscribers->second.end();) {
            const std::size_t dis1 = std::distance(iter, subscribers->second.begin());
            iter->m_callback(std::forward<Args>(args)...);
            const std::size_t dis2 = std::distance(iter, subscribers->second.begin());
            if (dis1 == dis2) ++iter;
        }

        if(subscribers->second.empty()) m_topics.erase(subscribers);
    }

    template <typename F>
    TopicsSubscriberID_t Subscribe(Topic topic, F&& callback)
    {
        auto& subscribers = m_topics[topic];
        subscribers.emplace_back(Subscriber { std::forward<F>(callback), ++m_current_id });
        return m_current_id;
    }

    // NOTE: DO NOT unsubscribe in callback
    void Unsubscribe(Topic topic, TopicsSubscriberID_t id)
    {
        // TODO: optimize deletion performance
        auto& subscribers = m_topics.at(topic);
        subscribers.erase(
            std::remove_if(subscribers.begin(), subscribers.end(),
                [&](const Subscriber& sub) { return sub.m_id == id; }),
            subscribers.end());
    }

    void CleanUp()
    {
        for (auto iter = m_topics.begin(); iter != m_topics.end();) {
            if (iter->second.empty()) iter = m_topics.erase(iter);
            else ++iter;
        }
    }
};
}
