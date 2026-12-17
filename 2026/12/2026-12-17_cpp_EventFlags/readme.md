# EventFlags - イベントフラグ管理クラス

## 概要

複数のイベントの発生状態を、単一の32ビット符号なし整数で
管理するEventFlagsクラスを実装せよ。

各ビットは独立したイベントの発生状態を表す。

## 実装要件

以下のクラスを実装すること。

```cpp
class EventFlags {
private:
    uint32_t flags = 0;

public:
    void set(uint32_t mask);
    void clear(uint32_t mask);
    void toggle(uint32_t mask);

    bool checkAny(uint32_t mask) const;
    bool checkAll(uint32_t mask) const;

    uint32_t consume(uint32_t mask);
    uint32_t get() const;
    void reset();
};
```

## 各メソッドの仕様

### set(mask)
maskで指定されたビットを1にする。

### clear(mask)
maskで指定されたビットを0にする。

### toggle(mask)
maskで指定されたビットの状態を反転する。

### checkAny(mask)
指定されたビットのうち、1つ以上が1であればtrueを返す。

### checkAll(mask)
指定されたビットがすべて1であればtrueを返す。

### consume(mask)
指定されたビットのうち、現在1になっているビットを取得し、
取得したビットを0にする。

戻り値は取得したビットのビットマスクとする。

### get()
現在のフラグ全体を返す。

### reset()
すべてのフラグを0にする。

## 制約

- フラグの管理にはuint32_tを使用すること。
- 配列やコンテナを使用しないこと。
- 各メソッドの時間計算量はO(1)とすること。
- マルチスレッドへの対応は不要とする。
- maskが0の場合、checkAnyはfalse、
  checkAllはtrueを返すこと。

## テストコード

```cpp
#include <iostream>
#include <cstdint>
#include <cassert>

// ここにEventFlagsクラスを実装する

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
```

## 期待される出力

```text
All tests passed!
```
