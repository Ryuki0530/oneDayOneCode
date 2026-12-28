import java.util.HashSet;
import java.util.Set;

class MessageDeduplicator {
	private final Set<Integer> receivedIds = new HashSet<>();

	boolean receive(int id) {
		return receivedIds.add(id);
	}

	int size() {
		return receivedIds.size();
	}

	void reset() {
		receivedIds.clear();
	}
}

class Main {
    public static void main(String[] args) {
        MessageDeduplicator md = new MessageDeduplicator();

        System.out.println(md.receive(100)); // true
        System.out.println(md.receive(200)); // true
        System.out.println(md.receive(100)); // false
        System.out.println(md.size());       // 2

        md.reset();

        System.out.println(md.receive(100)); // true
    }
}

