#include <cassert>
#include <cstdint>
#include <iostream>

class EventFlags {
private:
	uint32_t flags = 0;

public:
	void set(uint32_t mask) {
		flags |= mask;
	}

	void clear(uint32_t mask) {
		flags &= ~mask;
	}

	void toggle(uint32_t mask) {
		flags ^= mask;
	}

	bool checkAny(uint32_t mask) const {
		return (flags & mask) != 0;
	}

	bool checkAll(uint32_t mask) const {
		return (flags & mask) == mask;
	}

	uint32_t consume(uint32_t mask) {
		const uint32_t consumed = flags & mask;
		flags &= ~mask;
		return consumed;
	}

	uint32_t get() const {
		return flags;
	}

	void reset() {
		flags = 0;
	}
};


int main() {
    constexpr uint32_t RX_READY = 1u << 0;
    constexpr uint32_t TX_READY = 1u << 1;
    constexpr uint32_t ERROR    = 1u << 2;
    constexpr uint32_t TIMEOUT  = 1u << 3;

    EventFlags events;

    assert(events.get() == 0);

    events.set(RX_READY | TX_READY);

    assert(events.checkAny(RX_READY | ERROR));
    assert(events.checkAll(RX_READY | TX_READY));
    assert(!events.checkAll(RX_READY | ERROR));

    events.toggle(ERROR);
    assert(events.get() == 0b0111);

    events.clear(TX_READY);
    assert(events.get() == 0b0101);

    uint32_t consumed = events.consume(RX_READY | TIMEOUT);

    assert(consumed == RX_READY);
    assert(events.get() == ERROR);

    assert(!events.checkAny(0));
    assert(events.checkAll(0));

    events.reset();
    assert(events.get() == 0);

    std::cout << "All tests passed!" << std::endl;

    return 0;
}