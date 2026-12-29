#include <iostream>
#include <map>
#include <stdexcept>

class SparseVector {
public:
	void set(int index, int value) {
		if (index < 0) {
			throw std::invalid_argument("index must be non-negative");
		}

		if (value == 0) {
			values_.erase(index);
		} else {
			values_[index] = value;
		}
	}

	int get(int index) const {
		const auto it = values_.find(index);
		return it == values_.end() ? 0 : it->second;
	}

	long long dot(const SparseVector& other) const {
		auto it1 = values_.begin();
		auto it2 = other.values_.begin();
		long long result = 0;

		while (it1 != values_.end() && it2 != other.values_.end()) {
			if (it1->first == it2->first) {
				result += static_cast<long long>(it1->second) * it2->second;
				++it1;
				++it2;
			} else if (it1->first < it2->first) {
				++it1;
			} else {
				++it2;
			}
		}

		return result;
	}

private:
	std::map<int, int> values_;
};

int main() {
	SparseVector a;
	a.set(0, 3);
	a.set(2, 5);
	a.set(5, 2);

	SparseVector b;
	b.set(0, 4);
	b.set(1, 7);
	b.set(5, 6);

	std::cout << "Dot Product: " << a.dot(b) << '\n';
	return 0;
}
