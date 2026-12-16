import java.util.BitSet;

class ResourceAllocator {
	private final int capacity;
	private final BitSet allocated;

	public ResourceAllocator(int capacity) {
		this.capacity = capacity;
		this.allocated = new BitSet(capacity);
	}

	public int allocate() {
		int id = allocated.nextClearBit(0);
		if (id >= capacity) {
			return -1;
		}
		allocated.set(id);
		return id;
	}

	public boolean release(int id) {
		if (id < 0 || id >= capacity || !allocated.get(id)) {
			return false;
		}
		allocated.clear(id);
		return true;
	}

	public int availableCount() {
		return capacity - allocated.cardinality();
	}
}

public class Main {
    public static void main(String[] args) {
        ResourceAllocator allocator = new ResourceAllocator(3);

        System.out.println(allocator.allocate());       // 0
        System.out.println(allocator.allocate());       // 1
        System.out.println(allocator.allocate());       // 2
        System.out.println(allocator.allocate());       // -1

        System.out.println(allocator.release(1));       // true
        System.out.println(allocator.release(1));       // false
        System.out.println(allocator.availableCount()); // 1
        System.out.println(allocator.allocate());       // 1
        System.out.println(allocator.availableCount()); // 0
    }
}
