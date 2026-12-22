# BidirectionalMap

## 使用言語
Java

## 想定所要時間
15～20分

## 問題概要
キーから値を検索するだけでなく、値からキーを逆引きできる
双方向マップを実装してください。

通常のHashMapとは異なり、キーと値の両方が一意であるものとします。

## 実装要件

ジェネリクスを使用して、BidirectionalMap<K, V>クラスを作成してください。

以下のメソッドを実装してください。

### boolean put(K key, V value)
- キーと値の組を登録する。
- 同じキーが存在する場合は値を更新する。
- 値が別のキーに登録されている場合は、状態を変更せずfalseを返す。
- 登録または更新に成功した場合はtrueを返す。

### V get(K key)
- キーに対応する値を返す。
- 存在しない場合はnullを返す。

### K getKey(V value)
- 値に対応するキーを返す。
- 存在しない場合はnullを返す。

### boolean remove(K key)
- 指定したキーと値の組を削除する。
- 削除に成功した場合はtrue、存在しない場合はfalseを返す。

### int size()
- 登録されている組の数を返す。

## 実行例

BidirectionalMap<Integer, String> map = new BidirectionalMap<>();

map.put(1, "Alice");       // true
map.put(2, "Bob");         // true
map.get(1);                // Alice
map.getKey("Bob");         // 2

map.put(3, "Alice");       // false
map.put(1, "Charlie");     // true
map.getKey("Alice");       // null
map.getKey("Charlie");     // 1

map.remove(2);             // true
map.getKey("Bob");         // null
map.size();                // 1

## 制約
- Java標準ライブラリのみ使用する。
- 検索処理で全要素の走査を行わない。
- nullの登録はIllegalArgumentExceptionとする。
- 更新や削除時も双方向の対応関係を維持する。

## 完了条件
mainメソッドで実行例のすべての動作を確認できること。