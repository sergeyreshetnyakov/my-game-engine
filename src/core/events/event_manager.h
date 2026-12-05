#pragma once

#include <memory>
#include <typeindex>
#include <unordered_map>

#include "./event.h"

namespace events {

class EventManager {
   private:
    std::unordered_map<std::type_index, std::unique_ptr<IEvent>> events;

   public:
    EventManager() = default;
    template <typename Payload>
    Event<Payload>& get() {
        const auto key = std::type_index(typeid(Payload));
        auto it = events.find(key);
        if (it == events.end()) {
            auto event_ptr = std::make_unique<Event<Payload>>();
            auto* raw_event_ptr = event_ptr.get();
            events.emplace(key, std::move(event_ptr));
            return *raw_event_ptr;
        }
        return *static_cast<Event<Payload>*>(it->second.get());
    }

    template <typename Payload>
    void emit(const Payload& payload) {
        get<Payload>().emit(payload);
    }
};

inline std::shared_ptr<EventManager> create_event_manager() {
    return std::make_shared<EventManager>();
}
};  // namespace events
