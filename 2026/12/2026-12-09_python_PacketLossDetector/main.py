class PacketLossDetector:
	def __init__(self):
		self.reset()

	def receive(self, sequence: int) -> list[int]:
		if not isinstance(sequence, int) or not 0 <= sequence <= 255:
			raise ValueError("sequence must be an integer from 0 to 255")

		if self._latest is None:
			self._latest = sequence
			return []

		distance = (sequence - self._latest) % 256

		if distance == 0:
			self._duplicate_count += 1
			return []

		if distance <= 127:
			newly_missing = [
				(self._latest + offset) % 256
				for offset in range(1, distance)
			]
			self._missing.update(newly_missing)
			self._latest = sequence

			# Keep only gaps that remain within the allowed backward window.
			self._missing = {
				missing
				for missing in self._missing
				if (self._latest - missing) % 256 <= 127
			}
			return newly_missing

		# A packet behind the latest sequence can only be accepted if it fills
		# a gap that is still being tracked.
		self._missing.discard(sequence)
		return []

	def get_missing(self) -> list[int]:
		return sorted(self._missing)

	def get_duplicate_count(self) -> int:
		return self._duplicate_count

	def reset(self) -> None:
		self._latest: int | None = None
		self._missing: set[int] = set()
		self._duplicate_count = 0


detector = PacketLossDetector()

print(detector.receive(10))
# []

print(detector.receive(11))
# []

print(detector.receive(14))
# [12, 13]

print(detector.get_missing())
# [12, 13]

print(detector.receive(12))
# []

print(detector.get_missing())
# [13]

print(detector.receive(14))
# []

print(detector.get_duplicate_count())
# 1

detector.reset()

print(detector.receive(254))
# []

print(detector.receive(1))
# [255, 0]

print(detector.get_missing())
# [0, 255]
