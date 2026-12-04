# BitmapResourceAllocator

## 概要

有限個のリソースをビットマップによって管理する
BitmapResourceAllocatorクラスを実装してください。

各リソースには0からcapacity - 1までのIDが割り当てられています。

ビットの状態によって、各リソースの使用状況を管理します。

- 0：未使用
- 1：使用中

単一リソースの割り当てだけでなく、連続した複数の
リソースの割り当てにも対応してください。

## 実装するクラス

```java
class BitmapResourceAllocator {
    public BitmapResourceAllocator(int capacity) {}

    public int allocate() {}

    public int allocateContiguous(int count) {}

    public boolean release(int id) {}

    public boolean isAllocated(int id) {}

    public int availableCount() {}
}
```

## 各メソッドの仕様

### BitmapResourceAllocator(int capacity)

指定された個数のリソースを管理するインスタンスを生成する。

初期状態では、すべてのリソースを未使用とする。

capacityが0以下の場合はIllegalArgumentExceptionを送出する。

### int allocate()

未使用のリソースのうち、最も小さいIDを割り当てる。

割り当てたリソースのIDを返す。

空きリソースが存在しない場合は-1を返す。

### int allocateContiguous(int count)

指定された個数の連続した未使用リソースを割り当てる。

複数の候補が存在する場合は、開始IDが最も小さい領域を選択する。

割り当てに成功した場合は、領域の開始IDを返す。

十分な連続領域が存在しない場合は-1を返す。
この場合、リソースの使用状態を変更してはならない。

countが0以下の場合はIllegalArgumentExceptionを送出する。

### boolean release(int id)

指定されたリソースを解放する。

解放に成功した場合はtrueを返す。

すでに未使用の場合、またはIDが範囲外の場合はfalseを返す。

### boolean isAllocated(int id)

指定されたリソースが使用中であるかを返す。

IDが範囲外の場合はfalseを返す。

### int availableCount()

現在未使用であるリソースの総数を返す。

## 実行例

```java
public class Main {
    public static void main(String[] args) {
        BitmapResourceAllocator allocator =
            new BitmapResourceAllocator(8);

        System.out.println(allocator.allocate());
        // 0

        System.out.println(allocator.allocateContiguous(3));
        // 1

        System.out.println(allocator.availableCount());
        // 4

        System.out.println(allocator.release(2));
        // true

        System.out.println(allocator.isAllocated(2));
        // false

        System.out.println(allocator.allocateContiguous(2));
        // 4

        System.out.println(allocator.allocate());
        // 2

        System.out.println(allocator.allocateContiguous(3));
        // -1

        System.out.println(allocator.availableCount());
        // 2

        System.out.println(allocator.allocateContiguous(2));
        // 6

        System.out.println(allocator.allocate());
        // -1

        System.out.println(allocator.availableCount());
        // 0
    }
}
```

## 制約

- Javaの標準ライブラリのみを使用すること。
- java.util.BitSetを使用すること。
- boolean型の配列によるリソース管理は禁止する。
- capacityの範囲外にリソースを割り当てないこと。
- 割り当てに失敗した場合は内部状態を変更しないこと。

## 発展課題（任意）

以下のメソッドを追加してください。

```java
public boolean releaseContiguous(int start, int count) {}

public int largestFreeBlock() {}
```

releaseContiguousは指定された連続領域を一括で解放する。

指定範囲に未使用リソースが含まれている場合、
または範囲が不正な場合は、内部状態を変更せずfalseを返す。

largestFreeBlockは、現在存在する最大の連続空き領域の
リソース数を返す。