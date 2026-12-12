class DebounceFilter:
	def __init__(self, threshold: int, initial_state: bool = False):
		if threshold < 1:
			raise ValueError("threshold must be at least 1")

		self._threshold = threshold
		self._initial_state = initial_state
		self._state = initial_state
		self._count = 0

	def update(self, value: bool) -> bool:
		if value == self._state:
			self._count = 0
		else:
			self._count += 1
			if self._count >= self._threshold:
				self._state = value
				self._count = 0
		return self._state

	def get_state(self) -> bool:
		return self._state

	def reset(self) -> None:
		self._state = self._initial_state
		self._count = 0


if __name__ == "__main__":
	f = DebounceFilter(3)

	inputs = [
		False, True, True, False,
		True, True, True,
		False, False, False
	]

	expected = [
		False, False, False, False,
		False, False, True,
		True, True, False
	]

	results = [f.update(v) for v in inputs]

	assert results == expected
	assert f.get_state() is False

	f.update(True)
	f.update(True)
	f.update(True)

	assert f.get_state() is True

	f.reset()
	assert f.get_state() is False

	# 連続回数のリセット確認
	f.update(True)
	f.update(True)
	f.reset()
	assert f.update(True) is False

	# threshold = 1
	f2 = DebounceFilter(1)
	assert f2.update(True) is True
	assert f2.update(False) is False

	# 初期状態がTrueの場合
	f3 = DebounceFilter(2, True)
	assert f3.update(False) is True
	assert f3.update(False) is False
	f3.reset()
	assert f3.get_state() is True

	# 不正なthreshold
	try:
		DebounceFilter(0)
	except ValueError:
		pass
	else:
		raise AssertionError("ValueError expected")

	print("All tests passed!")


if __name__ == "__main__":
    f = DebounceFilter(3)

    inputs = [
        False, True, True, False,
        True, True, True,
        False, False, False
    ]

    expected = [
        False, False, False, False,
        False, False, True,
        True, True, False
    ]

    results = [f.update(v) for v in inputs]

    assert results == expected
    assert f.get_state() is False

    f.update(True)
    f.update(True)
    f.update(True)

    assert f.get_state() is True

    f.reset()
    assert f.get_state() is False

    # 連続回数のリセット確認
    f.update(True)
    f.update(True)
    f.reset()
    assert f.update(True) is False

    # threshold = 1
    f2 = DebounceFilter(1)
    assert f2.update(True) is True
    assert f2.update(False) is False

    # 初期状態がTrueの場合
    f3 = DebounceFilter(2, True)
    assert f3.update(False) is True
    assert f3.update(False) is False
    f3.reset()
    assert f3.get_state() is True

    # 不正なthreshold
    try:
        DebounceFilter(0)
    except ValueError:
        pass
    else:
        raise AssertionError("ValueError expected")

    print("All tests passed!")