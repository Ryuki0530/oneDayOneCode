import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.function.Consumer;

class EventBus {
	private final Map<Class<?>, List<Consumer<?>>> listeners = new HashMap<>();

	public <T> void subscribe(Class<T> eventType, Consumer<T> listener) {
		List<Consumer<?>> eventListeners = listeners.computeIfAbsent(
			eventType, ignored -> new ArrayList<>()
		);
		for (Consumer<?> registered : eventListeners) {
			if (registered == listener) {
				return;
			}
		}
		eventListeners.add(listener);
	}

	public <T> boolean unsubscribe(Class<T> eventType, Consumer<T> listener) {
		List<Consumer<?>> eventListeners = listeners.get(eventType);
		if (eventListeners == null) {
			return false;
		}

		for (int i = 0; i < eventListeners.size(); i++) {
			if (eventListeners.get(i) == listener) {
				eventListeners.remove(i);
				if (eventListeners.isEmpty()) {
					listeners.remove(eventType);
				}
				return true;
			}
		}
		return false;
	}

	public void publish(Object event) {
		List<Consumer<?>> eventListeners = listeners.get(event.getClass());
		if (eventListeners == null) {
			return;
		}

		for (Consumer<?> listener : eventListeners) {
			deliver(listener, event);
		}
	}

	private <T> void deliver(Consumer<?> listener, Object event) {
		@SuppressWarnings("unchecked")
		Consumer<T> typedListener = (Consumer<T>) listener;
		@SuppressWarnings("unchecked")
		T typedEvent = (T) event;
		typedListener.accept(typedEvent);
	}

	public int subscriberCount(Class<?> eventType) {
		List<Consumer<?>> eventListeners = listeners.get(eventType);
		return eventListeners == null ? 0 : eventListeners.size();
	}

	public void clear() {
		listeners.clear();
	}
}

public class Main {
    public static void main(String[] args) {
        EventBus bus = new EventBus();

        Consumer<String> logger =
            message -> System.out.println("Log: " + message);

        Consumer<String> monitor =
            message -> System.out.println("Monitor: " + message);

        Consumer<Integer> sensor =
            value -> System.out.println("Sensor: " + value);

        bus.subscribe(String.class, logger);
        bus.subscribe(String.class, monitor);
        bus.subscribe(Integer.class, sensor);

        // 重複登録
        bus.subscribe(String.class, logger);

        bus.publish("System started");
        bus.publish(42);

        System.out.println(bus.subscriberCount(String.class));

        System.out.println(
            bus.unsubscribe(String.class, logger)
        );

        bus.publish("System stopped");

        System.out.println(
            bus.unsubscribe(String.class, logger)
        );

        bus.clear();

        System.out.println(bus.subscriberCount(String.class));

        bus.publish("No subscribers");
    }
}
