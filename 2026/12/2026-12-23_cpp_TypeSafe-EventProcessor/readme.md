# Type-Safe Event Processor

## 使用言語
C++17以上

## 所要時間
15〜25分

## 概要
異なるデータ型を持つ複数種類のイベントを、
単一のコンテナで管理・処理するプログラムを実装してください。

## 実装要件

### 1. イベントの定義

以下の3種類の構造体を定義してください。

- TemperatureEvent
  - double temperature

- ErrorEvent
  - int code
  - std::string message

- StatusEvent
  - bool active

### 2. イベント型の定義

std::variantを使用し、上記3種類の構造体を
格納できるEvent型を定義してください。

### 3. EventProcessorクラスの実装

以下のメンバ関数を実装してください。

- void addEvent(const Event& event)
  - イベントを内部のstd::vectorに追加する。

- void processAll()
  - 登録順にイベントを処理する。
  - std::visitを使用してイベントの種類に応じた出力を行う。
  - 処理完了後、すべてのイベントを削除する。

- std::size_t pendingCount() const
  - 未処理イベントの件数を返す。

## 入力例

TemperatureEvent{36.5}
ErrorEvent{404, "Device not found"}
StatusEvent{true}
TemperatureEvent{42.0}
StatusEvent{false}

## 期待出力

Pending events: 5
[Temperature] 36.5 C
[Error 404] Device not found
[Status] ACTIVE
[Temperature] 42.0 C
[Status] INACTIVE
Pending events: 0

## 制約

- std::variantとstd::visitを使用すること。
- void*やdynamic_castを使用しないこと。
- イベントが存在しない場合も正常に動作すること。

## 学習目的

- std::variantによる型安全な異種データ管理
- std::visitによる型別の処理
- コンパイル時の型判定