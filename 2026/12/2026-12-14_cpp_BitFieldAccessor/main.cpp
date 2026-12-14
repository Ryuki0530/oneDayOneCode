#include <cstdint>
#include <stdexcept>
#include <iostream>
#include <assert.h>

class BitFieldAccessor {
public:
	explicit BitFieldAccessor(std::uint32_t initialValue = 0)
		: data(initialValue) {}

	std::uint32_t get(int offset, int width) const {
		validateRange(offset, width);
		return (data >> offset) & maskFor(width);
	}

	void set(int offset, int width, std::uint32_t value) {
		validateRange(offset, width);
		const std::uint32_t mask = maskFor(width);
		const std::uint32_t shiftedMask = mask << offset;
		data = (data & ~shiftedMask) | ((value & mask) << offset);
	}

	std::uint32_t getData() const {
		return data;
	}

private:
	std::uint32_t data;

	static void validateRange(int offset, int width) {
		if (offset < 0 || offset >= 32 || width < 1 || width > 32 ||
			width > 32 - offset) {
			throw std::out_of_range("Invalid bit field range");
		}
	}

	static std::uint32_t maskFor(int width) {
		return width == 32 ? ~std::uint32_t{0}
						   : (std::uint32_t{1} << width) - 1;
	}
};



int main() {
    BitFieldAccessor field(0x00000000);

    field.set(4, 4, 0xA);

    assert(field.getData() == 0xA0);
    assert(field.get(4, 4) == 0xA);

    field.set(0, 4, 0xF);
    assert(field.getData() == 0xAF);

    field.set(4, 4, 0x2);
    assert(field.getData() == 0x2F);

    field.set(0, 4, 0xFF);
    assert(field.getData() == 0x2F);

    field.set(0, 32, 0xFFFFFFFF);
    assert(field.get(0, 32) == 0xFFFFFFFF);

    std::cout << "All tests passed!" << std::endl;
}