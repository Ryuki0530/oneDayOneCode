# PacketLossDetector

## 概要

通信パケットのシーケンス番号を監視し、
パケットの欠損および重複受信を検出するクラスを実装せよ。

シーケンス番号は0～255の整数であり、
255の次は0に戻るものとする。

## 実装するクラス

```python
class PacketLossDetector:
    def __init__(self):
        pass

    def receive(self, sequence: int) -> list[int]:
        pass

    def get_missing(self) -> list[int]:
        pass

    def get_duplicate_count(self) -> int:
        pass

    def reset(self) -> None:
        pass
```

## 各メソッドの仕様

### receive(sequence)

パケットのシーケンス番号を受け取る。

- 初回受信時は欠損を検出しない。
- 正常な連続受信の場合は空リストを返す。
- 番号が飛んだ場合は、新たに欠損した番号をリストで返す。
- 欠損していたパケットを後から受信した場合は、
  欠損管理対象から除外し、空リストを返す。
- 直前の最新パケットと同じ番号を受信した場合は、
  重複受信回数を加算し、空リストを返す。
- 遅延受信や重複受信では最新番号を更新しない。
- 0～255の範囲外の番号にはValueErrorを送出する。

### get_missing()

現在欠損しているシーケンス番号を
数値の昇順でリストとして返す。

### get_duplicate_count()

重複受信の累計回数を返す。

### reset()

すべての内部状態を初期化する。

## 実行例

```python
detector = PacketLossDetector()

print(detector.receive(10))
# []

print(detector.receive(11))
# []

print(detector.receive(14))
# [12, 13]

print(detector.get_missing())
# [12, 13]

print(detector.receive(12))
# []

print(detector.get_missing())
# [13]

print(detector.receive(14))
# []

print(detector.get_duplicate_count())
# 1

detector.reset()

print(detector.receive(254))
# []

print(detector.receive(1))
# [255, 0]

print(detector.get_missing())
# [0, 255]
```

## 制約

- Pythonの標準機能のみ使用すること。
- シーケンス番号の循環を考慮すること。
- 欠損番号は重複して管理しないこと。
- 最新番号からの前方への進行幅は127以下とする。
- 欠損パケットは最新番号との差が127以内の間に
  遅延受信するものとする。
- 最新番号から128以上離れた欠損番号は管理対象から除外する。
- 最新番号との重複および欠損パケットの遅延受信以外の
  過去パケットは入力されないものとする。
