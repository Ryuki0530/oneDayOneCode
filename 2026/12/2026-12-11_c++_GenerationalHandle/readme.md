# GenerationalHandle

## 概要

複数のリソースを管理し、ハンドルを介してアクセスする
ResourceManagerクラスを実装せよ。

単純なインデックスによるリソース管理では、
リソースを削除した後に同じインデックスを再利用すると、
古いハンドルから新しいリソースにアクセスできてしまう。

この問題を防ぐため、インデックスと世代番号（Generation）を
組み合わせたハンドルを実装する。

## 実装する構造体

```cpp
struct Handle {
    std::size_t index;
    std::uint64_t generation;
};
```

## 実装するクラス

```cpp
template <typename T>
class ResourceManager {
public:
    Handle create(const T& value);
    bool destroy(Handle handle);
    T* get(Handle handle);
    bool isValid(Handle handle) const;
    std::size_t size() const;
};
```

## 各メソッドの仕様

### create

- リソースを新規登録する。
- 登録したリソースに対応するハンドルを返す。
- 空きスロットが存在する場合は再利用する。
- 新規スロットの世代番号は0とする。

### destroy

- 指定されたハンドルに対応するリソースを破棄する。
- 破棄したスロットの世代番号を1増加させる。
- 破棄に成功した場合はtrueを返す。
- 無効なハンドルの場合はfalseを返す。

### get

- 指定されたリソースへのポインタを返す。
- ハンドルが無効な場合はnullptrを返す。

### isValid

以下の条件をすべて満たす場合にtrueを返す。

- インデックスが管理範囲内である。
- スロットにリソースが存在する。
- ハンドルとスロットの世代番号が一致する。

### size

- 現在存在する有効なリソースの数を返す。

## 動作確認

```cpp
#include <cassert>
#include <iostream>
#include <string>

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
```

## 期待される出力

```text
All tests passed!
```

## 制約

- C++17以上を使用すること。
- std::optionalを使用すること。
- リソースの破棄時にスロット自体を削除しないこと。
- 外部ライブラリを使用しないこと。
- 世代番号のオーバーフローは考慮しなくてよい。
- スレッド安全性は考慮しなくてよい。
- getで取得したポインタの永続的な有効性は保証しなくてよい。

