#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

struct Handle {
	std::size_t index;
	std::uint64_t generation;
};

template <typename T>
class ResourceManager {
public:
	Handle create(const T& value) {
		for (std::size_t i = 0; i < slots_.size(); ++i) {
			if (!slots_[i].resource) {
				slots_[i].resource.emplace(value);
				++size_;
				return Handle{i, slots_[i].generation};
			}
		}

		slots_.push_back(Slot{std::optional<T>{value}, 0});
		++size_;
		return Handle{slots_.size() - 1, 0};
	}

	bool destroy(Handle handle) {
		if (!isValid(handle)) {
			return false;
		}

		Slot& slot = slots_[handle.index];
		slot.resource.reset();
		++slot.generation;
		--size_;
		return true;
	}

	T* get(Handle handle) {
		if (!isValid(handle)) {
			return nullptr;
		}
		return &*slots_[handle.index].resource;
	}

	bool isValid(Handle handle) const {
		return handle.index < slots_.size() &&
			   slots_[handle.index].resource.has_value() &&
			   slots_[handle.index].generation == handle.generation;
	}

	std::size_t size() const {
		return size_;
	}

private:
	struct Slot {
		std::optional<T> resource;
		std::uint64_t generation;
	};

	std::vector<Slot> slots_;
	std::size_t size_ = 0;
};

int main() {
    ResourceManager<std::string> manager;

    Handle h1 = manager.create("Motor");
    Handle h2 = manager.create("Sensor");

    assert(manager.size() == 2);
    assert(manager.isValid(h1));
    assert(*manager.get(h1) == "Motor");

    assert(manager.destroy(h1));
    assert(!manager.isValid(h1));
    assert(manager.get(h1) == nullptr);
    assert(manager.size() == 1);

    Handle h3 = manager.create("Camera");

    // 破棄されたスロットの再利用
    assert(h1.index == h3.index);

    // 世代番号の更新
    assert(h1.generation != h3.generation);

    // 古いハンドルからアクセスできない
    assert(manager.get(h1) == nullptr);
    assert(!manager.destroy(h1));

    // 新しいハンドルは有効
    assert(manager.isValid(h3));
    assert(*manager.get(h3) == "Camera");
    assert(manager.size() == 2);

    // 範囲外アクセス
    assert(!manager.isValid(Handle{999, 0}));

    // 二重破棄
    assert(manager.destroy(h2));
    assert(!manager.destroy(h2));

    std::cout << "All tests passed!" << std::endl;

    return 0;
}