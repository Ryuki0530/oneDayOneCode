# FaultStatusManager（故障状態管理）

## 概要

8ビットの符号なし整数を使用して、システムの
複数の故障状態を管理するプログラムを作成せよ。

各ビットは独立した故障状態を表す。

## 開発環境

- 言語：C（C99以降）
- 使用可能：標準ライブラリ
- 想定時間：5〜10分

## 故障状態の定義

| ビット | 故障内容 |
|---|---|
| 0 | 通信異常 |
| 1 | 温度異常 |
| 2 | 電圧異常 |
| 3 | センサー異常 |
| 4〜7 | 予約領域 |

## 実装する関数

### void set_fault(uint8_t *status, uint8_t bit)

指定されたビットを1にする。

### void clear_fault(uint8_t *status, uint8_t bit)

指定されたビットを0にする。

### bool has_fault(uint8_t status, uint8_t bit)

指定されたビットが1であればtrueを返す。

### uint8_t count_faults(uint8_t status)

発生している故障の数を返す。

## 制約

- ビット演算を使用すること。
- 配列を使用しないこと。
- ビット番号が4以上の場合は操作を行わない。
- has_faultでは無効なビット番号に対してfalseを返す。
- count_faultsでは予約領域を集計対象外とする。

## 動作例

初期状態：0x00

set_fault(&status, 0);
set_fault(&status, 2);

状態：0x05
故障数：2

clear_fault(&status, 0);

状態：0x04
故障数：1

has_fault(status, 0); // false
has_fault(status, 2); // true