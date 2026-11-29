from enum import Enum, auto


class SensorState(Enum):
	NORMAL = auto()
	WARNING = auto()
	ERROR = auto()


class SensorStateMonitor:
	def __init__(self):
		self._state = SensorState.NORMAL
		self._history = []

	def update(self, value: float) -> SensorState:
		old_state = self._state

		if old_state is SensorState.NORMAL:
			if value >= 80:
				new_state = SensorState.ERROR
			elif value >= 50:
				new_state = SensorState.WARNING
			else:
				new_state = old_state
		elif old_state is SensorState.WARNING:
			if value >= 80:
				new_state = SensorState.ERROR
			elif value <= 40:
				new_state = SensorState.NORMAL
			else:
				new_state = old_state
		else:  # ERROR
			if value <= 40:
				new_state = SensorState.NORMAL
			elif value <= 70:
				new_state = SensorState.WARNING
			else:
				new_state = old_state

		if new_state is not old_state:
			self._state = new_state
			self._history.append((old_state, new_state, value))

		return self._state

	def get_state(self) -> SensorState:
		return self._state

	def get_history(self) -> list:
		return self._history.copy()

	def reset(self) -> None:
		self._state = SensorState.NORMAL
		self._history.clear()


monitor = SensorStateMonitor()

values = [30, 50, 48, 45, 40, 85, 75, 70, 35]

for value in values:
    state = monitor.update(value)
    print(value, state.name)

print("History:")

for old, new, value in monitor.get_history():
    print(old.name, "->", new.name, value)