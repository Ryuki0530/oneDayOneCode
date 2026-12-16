# ResourceAllocator

## 概要

有限個のリソースを管理するクラス ResourceAllocator を実装せよ。

各リソースには0から始まるIDが割り当てられており、
使用中または未使用の状態を持つ。

## 実装要件

以下のメソッドを実装せよ。

### ResourceAllocator(int capacity)

指定された個数のリソースを初期化する。
初期状態ではすべて未使用とする。

### int allocate()

未使用のリソースのうち、最小のIDを使用中にして返す。
空きが存在しない場合は -1 を返す。

### boolean release(int id)

指定されたリソースを解放する。

既に未使用、または範囲外のIDの場合は false を返す。
正常に解放できた場合は true を返す。

### int availableCount()

未使用のリソース数を返す。

## 実行例

```java
public class Main {
    public static void main(String[] args) {
        ResourceAllocator allocator = new ResourceAllocator(3);

        System.out.println(allocator.allocate());       // 0
        System.out.println(allocator.allocate());       // 1
        System.out.println(allocator.allocate());       // 2
        System.out.println(allocator.allocate());       // -1

        System.out.println(allocator.release(1));       // true
        System.out.println(allocator.release(1));       // false
        System.out.println(allocator.availableCount()); // 1
        System.out.println(allocator.allocate());       // 1
        System.out.println(allocator.availableCount()); // 0
    }
}
```

## 制約

- java.util.BitSet を使用すること。
- capacity は正の整数とする。
- マルチスレッドへの対応は不要とする。