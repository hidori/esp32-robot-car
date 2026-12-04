# ESP32-Robot Car

M5Stack Atom Lite と M5Stack Atom Motion を使用した Robot Car のプロジェクトです。

## 部材

- M5Stack Atom Lite 1個
- M5Stack Atom Motion 1個
- Geekservo 360 Degree Continuous Rotation Servo with Wheel 2個
- LEGO 64179 Technic, Liftarm, Modified Frame Thick 5 x 7 Open Center 1個
- LEGO 14720 Technic, Liftarm, Modified H-Shape Thick 3 x 5 Perpendicular 1個
- LEGO 32523 Technic, Liftarm Thick 1 x 3 2個
- LEGO 92911 Technic, Steering Ball Joint Large Receptacle 1個
- LEGO 99948 Technic, Ball Steel 18mm D 1個

## 接続

Atom Motion のサーボポートに、次のように接続する。

- S1 - 右車輪のサーボ
- S3 - 左車輪のサーボ

## 使用方法

### 最初の設定

1. Robot Car の電源を入れる。WiFi の設定がまだなければ設定モードで起動し、LED が青く点灯する
2. スマホや PC から、Robot Car の AP（SSID `robot-car-XXXX`、パスワード `P@ssw0rd`）に接続する
3. ブラウザで `http://192.168.4.1/` を開く
4. 「周囲の AP を検索」で接続先を選ぶか SSID を入力し、パスワードを入力して「保存」を押す
5. 本体ボタンを 2 秒長押しして走行モードに切り替える

### 走行

1. 走行モードで WiFi に接続すると、LED が緑に点灯する
2. 本体ボタンを短く押すと、自局の IP アドレスなどの状態がシリアルポートに出力される（115200bps）
3. 同じ WiFi につないだスマホや PC のブラウザで `http://robot-car-xxxx.local/`（xxxx は AP の SSID の下 4 桁を小文字にしたもの。設定ページにリンクがある）か `http://<IP アドレス>/` を開き、操作ページのボタンで操作する

- 本体ボタンを 2 秒長押しすると、設定モードと走行モードが切り替わる
- LED の表示の意味は、[docs/SPEC.md](docs/SPEC.md) の「LED 表示」を参照

## 開発環境

- IDE
  - Arduino IDE
- ボードマネージャ
  - M5Stack
- 依存ライブラリ
  - なし

## ディレクトリ構成

```text
.
├── .claude/                   # Claude Code の設定
├── .github/                   # GitHub の設定
├── docs/                      # 文書
│   ├── BACKLOG.md             # 課題管理
│   ├── SPEC.md                # プロジェクトターゲットの仕様書
│   └── TODO.md                # 作業項目
├── src/                       # スケッチの各部（責務ごとのフォルダに分けたもの）
├── test/                      # テスト
├── .gitignore                 # git の除外設定
├── AGENTS.md                  # コーディングエージェント指示書
├── CLAUDE.md                  # Claude Code 指示書
├── LICENSE                    # ライセンス条文
├── Makefile                   # 開発作業用のタスク定義
├── README.md                  # プロジェクトの主旨と概要（このファイル）
├── arduino-cli.yaml           # arduino-cli の設定
├── esp32-robot-car.ino        # スケッチ本体
├── mise.toml                  # mise の設定
└── renovate.json              # Renovate の設定
```

## ライセンス

このプロジェクトのライセンスは [LICENSE](LICENSE) を参照してください。
