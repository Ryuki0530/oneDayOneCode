from collections.abc import Callable
from typing import Any, Optional

class EventBus:
	def __init__(self) -> None:
		self._subscribers: dict[str, list[Callable[..., Any]]] = {}

	def subscribe(self, event_name: str, callback: Callable[..., Any]) -> None:
		subscribers = self._subscribers.setdefault(event_name, [])
		if not any(existing is callback for existing in subscribers):
			subscribers.append(callback)

	def unsubscribe(self, event_name: str, callback: Callable[..., Any]) -> bool:
		subscribers = self._subscribers.get(event_name)
		if subscribers is None:
			return False

		for index, existing in enumerate(subscribers):
			if existing is callback:
				del subscribers[index]
				if not subscribers:
					del self._subscribers[event_name]
				return True
		return False

	def publish(self, event_name: str, *args: Any, **kwargs: Any) -> int:
		callbacks = tuple(self._subscribers.get(event_name, ()))
		for callback in callbacks:
			callback(*args, **kwargs)
		return len(callbacks)

	def subscriber_count(self, event_name: str) -> int:
		return len(self._subscribers.get(event_name, ()))

	def clear(self, event_name: Optional[str] = None) -> None:
		if event_name is None:
			self._subscribers.clear()
		else:
			self._subscribers.pop(event_name, None)


def display_temperature(value):
    print(f"Temperature: {value}")


def check_temperature(value):
    if value > 80:
        print("WARNING: High temperature")


bus = EventBus()

bus.subscribe("temperature", display_temperature)
bus.subscribe("temperature", check_temperature)

print(bus.subscriber_count("temperature"))

print(bus.publish("temperature", 85))

print(bus.unsubscribe("temperature", check_temperature))

print(bus.publish("temperature", 90))

print(bus.publish("unknown"))

bus.clear()

print(bus.subscriber_count("temperature"))

