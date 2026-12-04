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
├── src/                       # スケッチの各部（責務ごとのフォルダに分けたもの）
├── test/                      # テスト
├── .gitignore                 # git の除外設定
├── AGENTS.md                  # コーディングエージェント指示書
├── BACKLOG.md                 # 課題管理
├── CLAUDE.md                  # Claude Code 指示書
├── LICENSE                    # ライセンス条文
├── Makefile                   # 開発作業用のタスク定義
├── README.md                  # プロジェクトの主旨と概要（このファイル）
├── SPEC.md                    # プロジェクトターゲットの仕様書
├── TODO.md                    # 作業項目
├── arduino-cli.yaml           # arduino-cli の設定
├── esp32-robot-car.ino        # スケッチ本体
├── mise.toml                  # mise の設定
└── renovate.json              # Renovate の設定
```

## ライセンス

このプロジェクトのライセンスは [LICENSE](LICENSE) を参照してください。
