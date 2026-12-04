import java.util.BitSet;

class BitmapResourceAllocator {
	private final int capacity;
	private final BitSet allocated;

	public BitmapResourceAllocator(int capacity) {
		if (capacity <= 0) {
			throw new IllegalArgumentException("capacity must be positive");
		}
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

	public int allocateContiguous(int count) {
		if (count <= 0) {
			throw new IllegalArgumentException("count must be positive");
		}
		if (count > capacity) {
			return -1;
		}

		int lastStart = capacity - count;
		int start = 0;
		while (start <= lastStart) {
			int nextAllocated = allocated.nextSetBit(start);
			if (nextAllocated < 0 || nextAllocated - start >= count) {
				allocated.set(start, start + count);
				return start;
			}
			start = nextAllocated + 1;
		}
		return -1;
	}

	public boolean release(int id) {
		if (id < 0 || id >= capacity || !allocated.get(id)) {
			return false;
		}
		allocated.clear(id);
		return true;
	}

	public boolean isAllocated(int id) {
		return id >= 0 && id < capacity && allocated.get(id);
	}

	public int availableCount() {
		return capacity - allocated.cardinality();
	}

	public boolean releaseContiguous(int start, int count) {
		if (count <= 0 || start < 0 || start > capacity - count) {
			return false;
		}
		int end = start + count;
		int firstFree = allocated.nextClearBit(start);
		if (firstFree < end) {
			return false;
		}
		allocated.clear(start, end);
		return true;
	}

	public int largestFreeBlock() {
		int largest = 0;
		int start = 0;
		while (start < capacity) {
			int nextAllocated = allocated.nextSetBit(start);
			int end = nextAllocated < 0 ? capacity : nextAllocated;
			largest = Math.max(largest, end - start);
			if (nextAllocated < 0) {
				break;
			}
			start = nextAllocated + 1;
		}
		return largest;
	}
}

public class Main {
	public static void main(String[] args) {
		BitmapResourceAllocator allocator = new BitmapResourceAllocator(8);
		System.out.println(allocator.allocate());
		System.out.println(allocator.allocateContiguous(3));
		System.out.println(allocator.availableCount());
		System.out.println(allocator.release(2));
		System.out.println(allocator.isAllocated(2));
		System.out.println(allocator.allocateContiguous(2));
		System.out.println(allocator.allocate());
		System.out.println(allocator.allocateContiguous(3));
		System.out.println(allocator.availableCount());
		System.out.println(allocator.allocateContiguous(2));
		System.out.println(allocator.allocate());
		System.out.println(allocator.availableCount());
	}
}
