# BitFieldAccessor

## 概要

32ビット符号なし整数に対して、指定された範囲の
ビットフィールドを取得・更新するクラスを実装せよ。

## 実装要件

BitFieldAccessorクラスを実装すること。

### メンバ変数

- uint32_t data

### メンバ関数

- BitFieldAccessor(uint32_t initialValue = 0)
  - 初期値を設定する。

- uint32_t get(int offset, int width) const
  - offsetからwidthビット分の値を取得する。

- void set(int offset, int width, uint32_t value)
  - 指定範囲のビットをvalueで上書きする。
  - 指定範囲外のビットは変更しない。
  - valueがwidthを超える場合は上位ビットを切り捨てる。

- uint32_t getData() const
  - 現在のdataを返す。

## 制約

- offsetは最下位ビットを0とする。
- 0 <= offset < 32
- 1 <= width <= 32
- offset + width <= 32
- 不正な引数にはstd::out_of_rangeを送出する。
- widthが32の場合も正しく動作すること。
- C++17以降を使用する。

## 動作例

```cpp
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
```