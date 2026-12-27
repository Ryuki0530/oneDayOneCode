def dict_diff(before, after):
	"""Return the added, removed, and updated entries between two dictionaries."""
	added = {key: after[key] for key in after.keys() - before.keys()}
	removed = {key: before[key] for key in before.keys() - after.keys()}
	updated = {
		key: (before[key], after[key])
		for key in before.keys() & after.keys()
		if before[key] != after[key]
	}

	return {"added": added, "removed": removed, "updated": updated}


def main():
	before = {"a": 10, "b": 20, "c": 30}
	after = {"a": 10, "b": 25, "d": 40}

	print(dict_diff(before, after))


if __name__ == "__main__":
	main()


