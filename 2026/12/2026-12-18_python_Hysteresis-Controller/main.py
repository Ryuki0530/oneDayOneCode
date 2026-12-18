class HysteresisController:
	def __init__(self, lower: float, upper: float):
		if lower >= upper:
			raise ValueError("lower must be less than upper")
		self.lower = lower
		self.upper = upper
		self._state = False

	def update(self, value: float) -> bool:
		if value >= self.upper:
			self._state = True
		elif value <= self.lower:
			self._state = False
		return self._state

	def get_state(self) -> bool:
		return self._state

	def reset(self) -> None:
		self._state = False


def main():
    controller = HysteresisController(40, 60)

    values = [30, 50, 60, 55, 45, 40, 50, 65, 59]

    for value in values:
        print(f"{value}: {controller.update(value)}")

    controller.reset()
    print(controller.get_state())


if __name__ == "__main__":
    main()
