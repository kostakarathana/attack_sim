#pragma once

#include <functional>
#include <string>
#include <typeindex>
#include <unordered_map>
#include <vector>

namespace sim {

// Simple event system for decoupled communication
class EventBus {
public:
    using HandlerID = uint32_t;

    template<typename EventType>
    HandlerID subscribe(std::function<void(const EventType&)> handler) {
        auto& handlers = m_handlers[typeid(EventType)];
        HandlerID id = m_nextId++;
        handlers.push_back({id, [handler](const void* event) {
            handler(*static_cast<const EventType*>(event));
        }});
        return id;
    }

    template<typename EventType>
    void publish(const EventType& event) {
        auto it = m_handlers.find(typeid(EventType));
        if (it != m_handlers.end()) {
            for (auto& handler : it->second) {
                handler.callback(&event);
            }
        }
    }

    void unsubscribe(HandlerID id) {
        for (auto& [type, handlers] : m_handlers) {
            handlers.erase(
                std::remove_if(handlers.begin(), handlers.end(),
                    [id](const Handler& h) { return h.id == id; }),
                handlers.end()
            );
        }
    }

    void clear() { m_handlers.clear(); }

    static EventBus& instance() {
        static EventBus bus;
        return bus;
    }

private:
    struct Handler {
        HandlerID id;
        std::function<void(const void*)> callback;
    };

    std::unordered_map<std::type_index, std::vector<Handler>> m_handlers;
    HandlerID m_nextId = 1;
};

} // namespace sim
