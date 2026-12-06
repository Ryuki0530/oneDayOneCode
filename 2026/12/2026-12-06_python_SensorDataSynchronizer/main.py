from bisect import bisect_left


class SensorDataSynchronizer:
	def __init__(self, tolerance: int):
		if tolerance < 0:
			raise ValueError("tolerance must be non-negative")
		self.tolerance = tolerance
		self._data: dict[str, dict[int, float]] = {}

	def add(self, sensor_id: str, timestamp: int, value: float) -> None:
		self._data.setdefault(sensor_id, {})[timestamp] = value

	def synchronize(self, timestamp: int) -> dict | None:
		if not self._data:
			return None

		synchronized = {}
		for sensor_id, readings in self._data.items():
			timestamps = sorted(readings)
			index = bisect_left(timestamps, timestamp)
			candidates = []
			if index < len(timestamps):
				candidates.append(timestamps[index])
			if index > 0:
				candidates.append(timestamps[index - 1])
			if not candidates:
				return None

			nearest = min(candidates, key=lambda item: (abs(item - timestamp), item))
			if abs(nearest - timestamp) > self.tolerance:
				return None
			synchronized[sensor_id] = (nearest, readings[nearest])

		return synchronized

	def purge(self, timestamp: int) -> int:
		removed = 0
		for readings in self._data.values():
			old_timestamps = [item for item in readings if item < timestamp]
			for item in old_timestamps:
				del readings[item]
			removed += len(old_timestamps)
		return removed


sync = SensorDataSynchronizer(tolerance=15)

sync.add("position", 100, 45.0)
sync.add("position", 120, 46.0)

sync.add("current", 105, 1.2)
sync.add("current", 125, 1.5)

sync.add("load", 108, 0.8)
sync.add("load", 130, 0.9)

print(sync.synchronize(110))
print(sync.synchronize(125))
print(sync.synchronize(200))

print(sync.purge(110))
print(sync.synchronize(110))
print(sync.synchronize(100))