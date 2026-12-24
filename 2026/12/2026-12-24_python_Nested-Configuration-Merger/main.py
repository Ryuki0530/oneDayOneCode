from copy import deepcopy


def merge_config(base: dict, override: dict) -> dict:
	"""Recursively merge configuration dictionaries without mutating inputs."""
	merged = deepcopy(base)

	for key, override_value in override.items():
		base_value = base.get(key)
		if isinstance(base_value, dict) and isinstance(override_value, dict):
			merged[key] = merge_config(base_value, override_value)
		else:
			merged[key] = deepcopy(override_value)

	return merged


def main():
    base = {
        "network": {
            "host": "localhost",
            "port": 8080
        },
        "debug": False,
        "devices": ["front", "rear"]
    }

    override = {
        "network": {
            "port": 9000,
            "timeout": 3
        },
        "debug": True,
        "devices": ["wrist"]
    }

    expected = {
        "network": {
            "host": "localhost",
            "port": 9000,
            "timeout": 3
        },
        "debug": True,
        "devices": ["wrist"]
    }

    # 基本的な結合
    result = merge_config(base, override)
    assert result == expected
    print("Test 1: PASS")

    # 空の辞書
    assert merge_config({}, {}) == {}
    assert merge_config(base, {}) == base
    assert merge_config({}, override) == override
    print("Test 2: PASS")

    # 異なる型の上書き
    assert merge_config({"a": {"b": 1}}, {"a": 10}) == {"a": 10}
    assert merge_config({"a": 10}, {"a": {"b": 1}}) == {"a": {"b": 1}}
    print("Test 3: PASS")

    # 深い入れ子構造
    assert merge_config(
        {"a": {"b": {"c": 1}}},
        {"a": {"b": {"d": 2}}}
    ) == {"a": {"b": {"c": 1, "d": 2}}}
    print("Test 4: PASS")

    # 元の辞書が変更されていないこと
    assert base["network"]["port"] == 8080
    assert "timeout" not in base["network"]
    assert "host" not in override["network"]
    print("Test 5: PASS")

    # 結合結果と元の辞書の独立性
    result["network"]["host"] = "example.com"
    result["devices"].append("side")

    assert base["network"]["host"] == "localhost"
    assert override["devices"] == ["wrist"]
    print("Test 6: PASS")

    print("\nAll tests passed!")


if __name__ == "__main__":
    main()