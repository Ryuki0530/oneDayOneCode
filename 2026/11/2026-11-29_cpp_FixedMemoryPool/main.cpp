#include <array>
#include <cstddef>
#include <iostream>


template <typename T, std::size_t N>
class FixedMemoryPool {
	static_assert(N > 0, "N must be at least 1");

public:
	FixedMemoryPool() = default;

	FixedMemoryPool(const FixedMemoryPool&) = delete;
	FixedMemoryPool& operator=(const FixedMemoryPool&) = delete;
	FixedMemoryPool(FixedMemoryPool&&) = delete;
	FixedMemoryPool& operator=(FixedMemoryPool&&) = delete;

	T* allocate() {
		for (std::size_t i = 0; i < N; ++i) {
			if (!used_[i]) {
				used_[i] = true;
				++usedCount_;
				return &storage_[i];
			}
		}
		return nullptr;
	}

	bool release(T* ptr) {
		if (ptr == nullptr) {
			return false;
		}

		for (std::size_t i = 0; i < N; ++i) {
			if (ptr == &storage_[i]) {
				if (!used_[i]) {
					return false;
				}
				used_[i] = false;
				--usedCount_;
				return true;
			}
		}
		return false;
	}

	std::size_t capacity() const {
		return N;
	}

	std::size_t available() const {
		return N - usedCount_;
	}

	std::size_t used() const {
		return usedCount_;
	}

	bool isFull() const {
		return usedCount_ == N;
	}

private:
	std::array<T, N> storage_{};
	std::array<bool, N> used_{};
	std::size_t usedCount_ = 0;
};


int main() {
    FixedMemoryPool<int, 3> pool;

    int* a = pool.allocate();
    int* b = pool.allocate();
    int* c = pool.allocate();

    *a = 10;
    *b = 20;
    *c = 30;

    std::cout << pool.capacity() << std::endl;
    std::cout << pool.used() << std::endl;
    std::cout << pool.available() << std::endl;
    std::cout << pool.isFull() << std::endl;

    std::cout << (pool.allocate() == nullptr) << std::endl;

    std::cout << pool.release(b) << std::endl;
    std::cout << pool.release(b) << std::endl;

    int* d = pool.allocate();
    *d = 40;

    std::cout << (b == d) << std::endl;
    std::cout << *d << std::endl;

    int external = 100;
    std::cout << pool.release(&external) << std::endl;
    std::cout << pool.release(nullptr) << std::endl;

    return 0;
}