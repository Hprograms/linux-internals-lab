# linux-internals-lab

<!-- リポジトリの一行概要をここに書く（例：Linux VM 上で OS・コンピュータアーキテクチャの仕組みを実験し、インフラ技術と結びつけて理解するための検証リポジトリ） -->

## 背景・目的

<!-- なぜこの検証を始めたのか、何を大事にして取り組むのかを記載 -->

- 
- 

## 目指すゴール

<!-- 例：Docker や nginx などのインフラ技術を、OS・カーネルの仕組みから自分の言葉で説明できるようになる -->

- 

## 検証環境

| 項目 | 環境 |
| :--- | :--- |
| ホスト OS | <!-- 例：Windows 11 --> |
| CPU | <!-- 例：Ryzen (8C/16T) --> |
| メモリ | <!-- 例：16GB --> |
| 仮想化基盤 | <!-- 例：VirtualBox / VMware / WSL2 など --> |
| ゲスト OS | <!-- 例：Ubuntu 24.04 LTS --> |
| カーネル | <!-- 例：`uname -r` の結果 --> |
| 主なツール | <!-- 例：gcc, g++, make, strace, perf, tcpdump など --> |

環境構築の手順は [docs/setup.md](./docs/setup.md) を参照。

## ディレクトリ構成

| ディレクトリ / ファイル | 内容 |
| :--- | :--- |
| [docs/setup.md](./docs/setup.md) | VM 環境構築・使用ツールのセットアップ記録 |
| [01-process-thread/](./01-process-thread/) | プロセス・スレッド（`fork`/`exec`、コンテキストスイッチ、マルチスレッド） |
| [02-memory/](./02-memory/) | メモリ管理（仮想メモリ、ページフォルト、スタック/ヒープ、`/proc` 観察） |
| [03-cpu-arch/](./03-cpu-arch/) | CPU・コンピュータアーキテクチャ（マルチコア並列実行、CPU キャッシュ、負荷計測） |
| [04-network/](./04-network/) | ネットワーク（ソケット通信、TCP 挙動、Linux ネットワークスタック観察） |
| [05-container-infra/](./05-container-infra/) | コンテナ・インフラ連携（namespace、cgroups、Docker、nginx のプロセスモデル） |

## 進捗

- [ ] STEP 1: Linux 環境の構築 ([docs/setup.md](./docs/setup.md))
- [ ] STEP 2: プロセス・スレッド ([01-process-thread/](./01-process-thread/))
- [ ] STEP 3: メモリ管理 ([02-memory/](./02-memory/))
- [ ] STEP 4: CPU・コンピュータアーキテクチャ ([03-cpu-arch/](./03-cpu-arch/))
- [ ] STEP 5: ネットワーク ([04-network/](./04-network/))
- [ ] STEP 6: コンテナ・インフラ連携 ([05-container-infra/](./05-container-infra/))

## 主な学び・まとめ

<!-- 検証を進めていく中で得られた代表的な気づきを随時追記 -->

- 

## 参考資料

<!-- 参考にした書籍・記事・ドキュメントを記載 -->

- 
