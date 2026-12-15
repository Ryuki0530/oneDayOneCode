class DebounceFilter:
	def __init__(self, threshold: int, initial_state: bool = False):
		if threshold < 1:
			raise ValueError("threshold must be at least 1")

		self.threshold = threshold
		self._initial_state = initial_state
		self._state = initial_state
		self._consecutive_count = 0

	def update(self, value: bool) -> bool:
		if value == self._state:
			self._consecutive_count = 0
		else:
			self._consecutive_count += 1
			if self._consecutive_count >= self.threshold:
				self._state = value
				self._consecutive_count = 0

		return self._state

	def get_state(self) -> bool:
		return self._state

	def reset(self) -> None:
		self._state = self._initial_state
		self._consecutive_count = 0



def main():
    debounce = DebounceFilter(threshold=3)

    inputs = [
        True, False, True,
        True, True, False,
        False, True, False,
        False, False
    ]

    for value in inputs:
        print(f"{value} -> {debounce.update(value)}")


if __name__ == "__main__":
    main()