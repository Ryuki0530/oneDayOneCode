#include <cstdint>
#include <stdexcept>
#include <cassert>
#include <iostream>

class BitRegisterManager {
private:
	std::uint32_t value;

	static void validatePosition(int position) {
		if (position < 0 || position > 31) {
			throw std::out_of_range("bit position must be between 0 and 31");
		}
	}

	static void validateField(int offset, int width) {
		if (offset < 0 || offset > 31 || width < 1 || width > 32 ||
			width > 32 - offset) {
			throw std::out_of_range("invalid bit field range");
		}
	}

	static std::uint32_t maskForWidth(int width) {
		return width == 32 ? ~std::uint32_t{0}
						   : (std::uint32_t{1} << width) - 1;
	}

public:
	explicit BitRegisterManager(std::uint32_t initialValue = 0)
		: value(initialValue) {}

	void setBit(int position) {
		validatePosition(position);
		value |= std::uint32_t{1} << position;
	}

	void clearBit(int position) {
		validatePosition(position);
		value &= ~(std::uint32_t{1} << position);
	}

	void toggleBit(int position) {
		validatePosition(position);
		value ^= std::uint32_t{1} << position;
	}

	bool getBit(int position) const {
		validatePosition(position);
		return (value & (std::uint32_t{1} << position)) != 0;
	}

	void writeField(int offset, int width, std::uint32_t data) {
		validateField(offset, width);
		const std::uint32_t fieldMask = maskForWidth(width);
		const std::uint32_t shiftedMask = fieldMask << offset;
		value = (value & ~shiftedMask) | ((data & fieldMask) << offset);
	}

	std::uint32_t readField(int offset, int width) const {
		validateField(offset, width);
		return (value >> offset) & maskForWidth(width);
	}

	std::uint32_t getValue() const {
		return value;
	}

	void reset() {
		value = 0;
	}
};


int main() {
    BitRegisterManager reg;

    reg.setBit(0);
    reg.setBit(3);
    assert(reg.getValue() == 9);

    reg.clearBit(0);
    assert(reg.getValue() == 8);

    reg.toggleBit(2);
    assert(reg.getValue() == 12);

    assert(reg.getBit(3) == true);
    assert(reg.getBit(0) == false);

    reg.writeField(4, 4, 10);
    assert(reg.getValue() == 172);
    assert(reg.readField(4, 4) == 10);

    reg.writeField(4, 4, 31);
    assert(reg.readField(4, 4) == 15);
    assert(reg.getValue() == 252);

    reg.reset();
    assert(reg.getValue() == 0);

    reg.setBit(31);
    assert(reg.getValue() == 0x80000000u);

    reg.writeField(0, 32, 0xFFFFFFFFu);
    assert(reg.getValue() == 0xFFFFFFFFu);
    assert(reg.readField(0, 32) == 0xFFFFFFFFu);

    try {
        reg.setBit(32);
        assert(false);
    } catch (const std::out_of_range&) {
        assert(reg.getValue() == 0xFFFFFFFFu);
    }

    std::cout << "All tests passed!" << std::endl;

    return 0;
}
