# FixedMemoryPool

## 概要

固定サイズのメモリ領域を事前に確保し、
必要に応じて領域の貸し出しと返却を行う
メモリプールを実装してください。

組込みシステムやリアルタイムシステムでは、
動的メモリ確保による処理時間のばらつきや
メモリの断片化を抑制するために、
固定長メモリプールが利用されることがあります。

## 実装要件

以下のクラステンプレートを実装してください。

```cpp
template <typename T, std::size_t N>
class FixedMemoryPool {
public:
    FixedMemoryPool();

    T* allocate();
    bool release(T* ptr);

    std::size_t capacity() const;
    std::size_t available() const;
    std::size_t used() const;
    bool isFull() const;
};
```

Tは格納するデータ型、Nは最大格納数を表します。

## 各メンバ関数の仕様

### allocate()

- 未使用の領域を1つ確保する。
- 確保した領域のポインタを返す。
- 確保可能な領域が存在しない場合はnullptrを返す。
- 使用中の領域を重複して貸し出してはならない。

### release(T* ptr)

- 指定された領域を未使用状態に戻す。
- 正常に返却できた場合はtrueを返す。
- 以下の場合はfalseを返す。
  - nullptrが指定された場合
  - メモリプール外のポインタが指定された場合
  - 既に返却済みの領域が指定された場合

### capacity()

メモリプールの最大格納数を返す。

### available()

現在利用可能な領域数を返す。

### used()

現在使用中の領域数を返す。

### isFull()

すべての領域が使用中の場合にtrueを返す。

## 制約

- std::arrayを使用すること。
- new、delete、malloc、freeは使用しないこと。
- Nは1以上とする。
- Tはデフォルト構築可能な型とする。
- スレッドセーフである必要はない。
- メモリプールのコピーおよびムーブは禁止すること。
- 領域の返却時にデータを初期化する必要はない。
- オブジェクトの生成・破棄ではなく、
  事前に生成されたオブジェクトの貸し出しを管理する。

## 実行例

```cpp
#include <iostream>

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
```

## 期待される出力

```text
3
3
0
1
1
1
0
1
40
0
0
```


