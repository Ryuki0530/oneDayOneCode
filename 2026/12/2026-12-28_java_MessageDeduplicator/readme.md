# MessageDeduplicator（重複メッセージ検出）

## 概要

受信したメッセージIDを管理し、重複したメッセージを検出するクラスを実装してください。

## 実装仕様

MessageDeduplicatorクラスに以下のメソッドを実装する。

- boolean receive(int id)
  - 未受信のIDなら記録してtrueを返す。
  - 受信済みのIDならfalseを返す。

- int size()
  - 記録されているIDの数を返す。

- void reset()
  - 受信履歴をすべて削除する。

## 動作例

```java
MessageDeduplicator md = new MessageDeduplicator();

System.out.println(md.receive(100)); // true
System.out.println(md.receive(200)); // true
System.out.println(md.receive(100)); // false
System.out.println(md.size());       // 2

md.reset();

System.out.println(md.receive(100)); // true
```

## 制約

- HashSetを使用すること。
- receiveの平均時間計算量をO(1)とすること。