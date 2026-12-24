#include <iostream>
#include <string>
#include <variant>
#include <vector>

struct TemperatureEvent {
    double temperature;
};

struct ErrorEvent {
    int code;
    std::string message;
};

struct StatusEvent {
    bool active;
};

using Event = std::variant<TemperatureEvent, ErrorEvent, StatusEvent>;

class EventProcessor {
public:
    void addEvent(const Event& event) {
        events_.push_back(event);
    }

    void processAll() {
        for (const Event& event : events_) {
            std::visit([](const auto& value) {
                using T = std::decay_t<decltype(value)>;

                if constexpr (std::is_same_v<T, TemperatureEvent>) {
                    std::cout << "[Temperature] " << value.temperature << " C\n";
                } else if constexpr (std::is_same_v<T, ErrorEvent>) {
                    std::cout << "[Error " << value.code << "] " << value.message << '\n';
                } else if constexpr (std::is_same_v<T, StatusEvent>) {
                    std::cout << "[Status] " << (value.active ? "ACTIVE" : "INACTIVE") << '\n';
                }
            }, event);
        }

        events_.clear();
    }

    std::size_t pendingCount() const {
        return events_.size();
    }

private:
    std::vector<Event> events_;
};

int main() {
    EventProcessor processor;

    processor.addEvent(TemperatureEvent{36.5});
    processor.addEvent(ErrorEvent{404, "Device not found"});
    processor.addEvent(StatusEvent{true});
    processor.addEvent(TemperatureEvent{42.0});
    processor.addEvent(StatusEvent{false});

    std::cout << "Pending events: " << processor.pendingCount() << '\n';
    processor.processAll();
    std::cout << "Pending events: " << processor.pendingCount() << '\n';

    return 0;
}
