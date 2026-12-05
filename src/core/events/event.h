#pragma once
#include <cstdint>
#include <functional>
#include <unordered_map>
#include <utility>

namespace events {

using subscription_id = uint32_t;

class IEvent {
   public:
    virtual ~IEvent() = default;
};

template <typename Payload>
class Event : public IEvent {
   public:
    using Callback = std::function<void(const Payload&)>;
    Event() = default;

    subscription_id subscribe(Callback callback) {
        const auto id = last_subscription_id++;
        subscriptions.emplace(id, std::move(callback));
        return id;
    }

    void unsubscribe(subscription_id id) { subscriptions.erase(id); }

    void emit(const Payload& payload) {
        auto snapshot = subscriptions;
        for (const auto& [id, callback] : snapshot) {
            callback(payload);
        }
    }

   private:
    std::unordered_map<subscription_id, Callback> subscriptions;
    subscription_id last_subscription_id = 0;
};
};  // namespace events
