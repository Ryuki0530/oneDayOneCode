import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

interface EventListener {
	void onEvent(String eventType, String message);
}

class EventDispatcher {


	private final Map<String, List<EventListener>> listenersByEvent = new HashMap<>();

	public void subscribe(String eventType, EventListener listener) {
		List<EventListener> listeners = listenersByEvent.computeIfAbsent(
				eventType, key -> new ArrayList<>());
		for (EventListener registered : listeners) {
			if (registered == listener) {
				return;
			}
		}
		listeners.add(listener);
	}

	public boolean unsubscribe(String eventType, EventListener listener) {
		List<EventListener> listeners = listenersByEvent.get(eventType);
		if (listeners == null) {
			return false;
		}

		for (int i = 0; i < listeners.size(); i++) {
			if (listeners.get(i) == listener) {
				listeners.remove(i);
				if (listeners.isEmpty()) {
					listenersByEvent.remove(eventType);
				}
				return true;
			}
		}
		return false;
	}

	public void publish(String eventType, String message) {
		List<EventListener> listeners = listenersByEvent.get(eventType);
		if (listeners == null) {
			return;
		}
		for (EventListener listener : listeners) {
			listener.onEvent(eventType, message);
		}
	}

	public int listenerCount(String eventType) {
		List<EventListener> listeners = listenersByEvent.get(eventType);
		return listeners == null ? 0 : listeners.size();
	}

	public void clear(String eventType) {
		listenersByEvent.remove(eventType);
	}
}
public class Main {
    public static void main(String[] args) {
        EventDispatcher dispatcher = new EventDispatcher();

        EventListener logger = (type, message) -> {
            System.out.println("[LOG] " + type + ": " + message);
        };

        EventListener monitor = (type, message) -> {
            System.out.println("[MONITOR] " + message);
        };

        dispatcher.subscribe("ERROR", logger);
        dispatcher.subscribe("ERROR", monitor);
        dispatcher.subscribe("INFO", logger);

        // 重複登録
        dispatcher.subscribe("ERROR", logger);

        dispatcher.publish("ERROR", "Communication failed");
        dispatcher.publish("INFO", "System started");

        System.out.println(dispatcher.listenerCount("ERROR"));

        dispatcher.unsubscribe("ERROR", logger);

        dispatcher.publish("ERROR", "Connection lost");

        dispatcher.clear("ERROR");

        System.out.println(dispatcher.listenerCount("ERROR"));

        dispatcher.publish("UNKNOWN", "Unknown event");
    }
}
