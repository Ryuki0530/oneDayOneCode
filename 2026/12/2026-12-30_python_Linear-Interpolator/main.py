from bisect import bisect_left


class LinearInterpolator:
	def __init__(self, samples: list[tuple[float, float]]):
		if len(samples) < 2:
			raise ValueError("At least two samples are required")

		self.samples = sorted(samples, key=lambda sample: sample[0])
		self.timestamps = [sample[0] for sample in self.samples]

		if any(
			self.timestamps[index] == self.timestamps[index - 1]
			for index in range(1, len(self.timestamps))
		):
			raise ValueError("Sample timestamps must be unique")

	def interpolate(self, timestamp: float) -> float:
		if timestamp < self.timestamps[0] or timestamp > self.timestamps[-1]:
			raise ValueError("Timestamp is outside the sample range")

		right = bisect_left(self.timestamps, timestamp)
		if right < len(self.timestamps) and self.timestamps[right] == timestamp:
			return self.samples[right][1]

		t1, y1 = self.samples[right - 1]
		t2, y2 = self.samples[right]
		return y1 + (y2 - y1) * (timestamp - t1) / (t2 - t1)


samples = [
    (0, 10),
    (10, 30),
    (20, 40),
    (30, 60)
]

interpolator = LinearInterpolator(samples)

print(interpolator.interpolate(5))
print(interpolator.interpolate(15))
print(interpolator.interpolate(25))
print(interpolator.interpolate(10))