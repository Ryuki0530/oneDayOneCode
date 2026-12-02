#include <cassert>
#include <iostream>
#include <utility>

template <typename T>
class UniqueResourceManager {
private:
	T* resource;

public:
	explicit UniqueResourceManager(T* ptr = nullptr) noexcept
		: resource(ptr) {}

	~UniqueResourceManager() {
		delete resource;
	}

	UniqueResourceManager(const UniqueResourceManager&) = delete;
	UniqueResourceManager& operator=(const UniqueResourceManager&) = delete;

	UniqueResourceManager(UniqueResourceManager&& other) noexcept
		: resource(other.resource) {
		other.resource = nullptr;
	}

	UniqueResourceManager& operator=(UniqueResourceManager&& other) noexcept {
		if (this != &other) {
			reset(other.release());
		}
		return *this;
	}

	T* get() const noexcept {
		return resource;
	}

	T* release() noexcept {
		T* released = resource;
		resource = nullptr;
		return released;
	}

	void reset(T* ptr = nullptr) noexcept {
		if (resource != ptr) {
			delete resource;
			resource = ptr;
		}
	}

	bool hasResource() const noexcept {
		return resource != nullptr;
	}

	T& operator*() const {
		return *resource;
	}

	T* operator->() const noexcept {
		return resource;
	}
};


// UniqueResourceManager の実装

int main() {
    UniqueResourceManager<int> a(new int(100));

    assert(a.hasResource());
    assert(*a == 100);

    // ムーブコンストラクタ
    UniqueResourceManager<int> b(std::move(a));

    assert(!a.hasResource());
    assert(*b == 100);

    // リソースの置き換え
    b.reset(new int(200));

    assert(*b == 200);

    // ムーブ代入
    UniqueResourceManager<int> c(new int(300));

    c = std::move(b);

    assert(!b.hasResource());
    assert(*c == 200);

    // 自己ムーブ代入
    c = std::move(c);

    assert(*c == 200);

    // 同一ポインタによるreset
    c.reset(c.get());

    assert(*c == 200);

    // 所有権の放棄
    int* raw = c.release();

    assert(!c.hasResource());
    assert(*raw == 200);

    delete raw;

    // 空のインスタンス
    UniqueResourceManager<int> d;

    assert(!d.hasResource());
    assert(d.get() == nullptr);

    std::cout << "All tests passed!" << std::endl;

    return 0;
}