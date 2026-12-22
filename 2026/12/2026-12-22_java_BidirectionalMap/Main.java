import java.util.HashMap;
import java.util.Map;
import java.util.Objects;

class BidirectionalMap<K, V> {
	private final Map<K, V> keyToValue = new HashMap<>();
	private final Map<V, K> valueToKey = new HashMap<>();

	public boolean put(K key, V value) {
		requireNonNull(key, "key");
		requireNonNull(value, "value");

		K existingKey = valueToKey.get(value);
		if (existingKey != null && !Objects.equals(existingKey, key)) {
			return false;
		}

		V oldValue = keyToValue.put(key, value);
		if (oldValue != null) {
			valueToKey.remove(oldValue);
		}
		valueToKey.put(value, key);
		return true;
	}

	public V get(K key) {
		requireNonNull(key, "key");
		return keyToValue.get(key);
	}

	public K getKey(V value) {
		requireNonNull(value, "value");
		return valueToKey.get(value);
	}

	public boolean remove(K key) {
		requireNonNull(key, "key");
		V value = keyToValue.remove(key);
		if (value == null) {
			return false;
		}
		valueToKey.remove(value);
		return true;
	}

	public int size() {
		return keyToValue.size();
	}

	private static void requireNonNull(Object value, String name) {
		if (value == null) {
			throw new IllegalArgumentException(name + " must not be null");
		}
	}
}

public class Main {
	public static void main(String[] args) {
		BidirectionalMap<Integer, String> map = new BidirectionalMap<>();

		System.out.println(map.put(1, "Alice"));
		System.out.println(map.put(2, "Bob"));
		System.out.println(map.get(1));
		System.out.println(map.getKey("Bob"));

		System.out.println(map.put(3, "Alice"));
		System.out.println(map.put(1, "Charlie"));
		System.out.println(map.getKey("Alice"));
		System.out.println(map.getKey("Charlie"));

		System.out.println(map.remove(2));
		System.out.println(map.getKey("Bob"));
		System.out.println(map.size());
	}
}
