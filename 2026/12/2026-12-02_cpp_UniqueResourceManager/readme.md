# UniqueResourceManager

## 概要

動的に確保したリソースを安全に管理するための
テンプレートクラス `UniqueResourceManager<T>` を実装してください。

このクラスは `std::unique_ptr` を簡略化したものであり、
リソースの所有権を単一のインスタンスに限定します。

RAIIに基づき、インスタンスの破棄時には、
所有するリソースを自動的に解放してください。

## 実装するクラス

```cpp
template <typename T>
class UniqueResourceManager {
private:
    T* resource;

public:
    explicit UniqueResourceManager(T* ptr = nullptr);

    ~UniqueResourceManager();

    UniqueResourceManager(const UniqueResourceManager&) = delete;

    UniqueResourceManager& operator=(
        const UniqueResourceManager&) = delete;

    UniqueResourceManager(
        UniqueResourceManager&& other) noexcept;

    UniqueResourceManager& operator=(
        UniqueResourceManager&& other) noexcept;

    T* get() const noexcept;

    T* release() noexcept;

    void reset(T* ptr = nullptr) noexcept;

    bool hasResource() const noexcept;

    T& operator*() const;

    T* operator->() const noexcept;
};
```

## 機能要件

### 1. コンストラクタ・デストラクタ

- コンストラクタでリソースの所有権を取得する。
- デストラクタで所有するリソースを解放する。
- リソースを所有していない場合も安全に破棄できること。

### 2. コピーの禁止

コピーコンストラクタとコピー代入演算子を無効化する。

### 3. ムーブ処理

ムーブコンストラクタとムーブ代入演算子を実装する。

- 移動元から移動先へ所有権を移譲する。
- 移動元のポインタは nullptr にする。
- ムーブ代入時、移動先が既に所有しているリソースは解放する。
- 自己ムーブ代入でもリソースを失わないこと。

### 4. get()

管理しているポインタを返す。
所有権は移譲しない。

### 5. release()

管理しているポインタを返し、所有権を放棄する。

このとき、リソースの解放は行わない。
呼び出し元が解放の責任を負う。

### 6. reset()

現在所有しているリソースを解放し、
新しいポインタの所有権を取得する。

引数が省略された場合は nullptr を設定する。

現在所有しているポインタと同じポインタが渡された場合は、
何も行わないこと。

### 7. hasResource()

リソースを所有している場合は true、
それ以外の場合は false を返す。

### 8. 演算子のオーバーロード

operator* および operator-> を実装し、
通常のポインタと同様にリソースへアクセスできるようにする。

リソースを所有していない状態での間接参照は、
今回の動作保証の対象外とする。

## 動作確認

```cpp
#include <cassert>
#include <iostream>
#include <utility>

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
```

## 期待される出力

```text
All tests passed!
```

## 制約

- std::unique_ptr、std::shared_ptr の使用は禁止する。
- new[] で確保された配列は管理対象外とする。
- 同一リソースを複数のインスタンスへ登録しないこと。
- メモリリークを発生させないこと。
- 二重解放を発生させないこと。
- C++17以上を使用すること。

