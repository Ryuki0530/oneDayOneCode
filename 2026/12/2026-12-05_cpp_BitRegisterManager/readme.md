# BitRegisterManager

## 概要

32ビットの符号なし整数をレジスタとして扱い、
特定のビットやビット範囲に対する読み書きを行う
BitRegisterManagerクラスを実装してください。

組込みシステムにおけるハードウェアレジスタの操作を
ソフトウェア上で模擬することを目的とします。

## 実装するクラス

```cpp
class BitRegisterManager {
private:
    uint32_t value;

public:
    explicit BitRegisterManager(uint32_t initialValue = 0);

    void setBit(int position);
    void clearBit(int position);
    void toggleBit(int position);
    bool getBit(int position) const;

    void writeField(int offset, int width, uint32_t data);
    uint32_t readField(int offset, int width) const;

    uint32_t getValue() const;
    void reset();
};
```

## 各メソッドの仕様

### setBit(position)

指定されたビットを1に設定する。

### clearBit(position)

指定されたビットを0に設定する。

### toggleBit(position)

指定されたビットを反転する。

### getBit(position)

指定されたビットが1ならtrue、
0ならfalseを返す。

### writeField(offset, width, data)

offsetから始まるwidthビットの領域にdataを書き込む。

- 対象領域以外のビットは変更しない。
- dataがwidthビットで表現できない場合は、
  下位widthビットのみを書き込む。

### readField(offset, width)

offsetから始まるwidthビットの領域を読み出す。

読み出した値は最下位ビットに詰めて返す。

### getValue()

現在のレジスタの値を返す。

### reset()

すべてのビットを0にする。

## 制約

- レジスタの型にはuint32_tを使用する。
- 最下位ビットの位置を0とする。
- positionの有効範囲は0～31とする。
- offsetの有効範囲は0～31とする。
- widthの有効範囲は1～32とする。
- offset + widthは32以下とする。
- 不正な引数にはstd::out_of_rangeを送出する。
- 不正な引数によってレジスタの値を変更してはならない。
- std::bitsetは使用しない。
- 文字列への変換によるビット操作は禁止する。
- widthが32の場合にも正しく動作すること。

## 動作例

```cpp
#include <cassert>
#include <cstdint>
#include <iostream>
#include <stdexcept>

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
```

## 期待される出力

```text
All tests passed!
```

## 発展課題（任意）

以下のメソッドを追加してください。

- countSetBits()
  1になっているビットの個数を返す。

- rotateLeft(int amount)
  レジスタ全体を左方向に循環シフトする。

- rotateRight(int amount)
  レジスタ全体を右方向に循環シフトする。

循環シフトではamountが0以上の任意の整数であっても
正しく動作するようにしてください。