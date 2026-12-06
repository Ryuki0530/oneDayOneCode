# SensorDataSynchronizer

## 概要

複数のセンサーから取得されるデータを、
タイムスタンプに基づいて同期するクラスを実装せよ。

センサーごとにデータの取得周期が異なるため、
必ずしも同一時刻のデータが存在するとは限らない。

そこで、指定された基準時刻に最も近いデータを
各センサーから取得し、同期されたデータを生成する。

## 実行環境

- Windows 11
- Visual Studio Code
- Python 3.10以上
- 外部ライブラリ使用禁止

## 実装要件

SensorDataSynchronizerクラスを実装せよ。

### 1. コンストラクタ

```python
def __init__(self, tolerance: int):
```

- toleranceは許容する時刻の誤差とする。
- タイムスタンプの単位はミリ秒とする。
- toleranceが負の場合はValueErrorを送出する。

### 2. センサーデータの追加

```python
def add(self, sensor_id: str, timestamp: int, value: float) -> None:
```

- 指定されたセンサーにデータを追加する。
- 未登録のセンサーは自動的に登録する。
- データの追加順序は時系列順とは限らない。
- 同一センサーの同一時刻のデータは上書きする。

### 3. データの同期

```python
def synchronize(self, timestamp: int) -> dict | None:
```

登録されているすべてのセンサーについて、
指定された時刻に最も近いデータを取得する。

以下の条件を満たすこと。

- 時刻の誤差がtolerance以下のデータを採用する。
- 誤差が等しい場合は古いデータを優先する。
- 一つでも条件を満たすデータが存在しない
  センサーがある場合はNoneを返す。
- センサーが一つも登録されていない場合も
  Noneを返す。
- 同期処理によって内部データを削除しない。

戻り値の形式は以下とする。

```python
{
    "sensor_id": (timestamp, value)
}
```

### 4. 古いデータの削除

```python
def purge(self, timestamp: int) -> int:
```

- 指定された時刻より古いデータをすべて削除する。
- 指定された時刻と等しいデータは削除しない。
- 削除したデータの総数を返す。
- データがなくなってもセンサーの登録は維持する。

## 実行例

```python
sync = SensorDataSynchronizer(tolerance=15)

sync.add("position", 100, 45.0)
sync.add("position", 120, 46.0)

sync.add("current", 105, 1.2)
sync.add("current", 125, 1.5)

sync.add("load", 108, 0.8)
sync.add("load", 130, 0.9)

print(sync.synchronize(110))
print(sync.synchronize(125))
print(sync.synchronize(200))

print(sync.purge(110))
print(sync.synchronize(110))
print(sync.synchronize(100))
```

## 期待される出力

```text
{'position': (100, 45.0), 'current': (105, 1.2), 'load': (108, 0.8)}
{'position': (120, 46.0), 'current': (125, 1.5), 'load': (130, 0.9)}
None
3
None
None
```

※ 辞書内の要素の順序は問わない。

