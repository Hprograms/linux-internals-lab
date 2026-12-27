# linux-internals-lab

Linux VM 上で OS・コンピュータアーキテクチャの内部動作を実験し、低レイヤの知識をインフラ技術と結びつけて理解するための検証リポジトリ。

## 背景・目的

Docker や nginx、クラウドサービスなど普段利用している技術に触れる中で、「それらの裏側ではどのような仕組みが動いているのか」に強い興味を持つようになった。OS やカーネル、コンピュータアーキテクチャといった低レイヤの仕組みを学ぶことで、技術を表面的に使うだけでなく、根本から理解して問題解決できるエンジニアになりたいと考えている。

本リポジトリでは、Linux VM 上で実際にプログラムを動かして挙動を観察し、**仮説 → 実験・観察 → 考察** のサイクルで理解を深めていく。また、OS 内部の知識を Docker や nginx、ネットワークといった実際のインフラ技術と結びつけて言語化することを重視する。

## 目指すゴール

- プロセス・メモリ・CPU などの OS / カーネル内部の動作を、実験結果をもとに自分の言葉で説明できる。
- インフラ技術を、低レイヤの観点から説明できる。（ex. Docker、nginx、TCPなど）
- 表面的な対処にとどまらず、仕組みに基づいて原因を切り分け・解決できる技術的土台を築く。
- コンピュータの仕組みを知る楽しさを深め、今以上にコンピュータを好きになる。

## 検証環境

| 項目 | 環境 |
| :--- | :--- |
| ホスト OS | Windows 11 Home |
| CPU | AMD Ryzen 5 5500 (6C/12T, 3.60 GHz) |
| メモリ | 16GB |
| 仮想化基盤 | VirtualBox 7.1.10 |
| ゲスト OS | Debian 13.8 (64-bit / amd64) |
| VM 割り当て | 4 vCPU / 4096 MB / ディスク 20GB（可変サイズ） |
| カーネル | `6.12.122+deb13-amd64` |
| 主なツール | <!-- 例：gcc, g++, make, strace, perf, tcpdump など --> |

環境構築の手順は [docs/setup.md](./docs/setup.md) を参照。

## ディレクトリ構成

| ディレクトリ / ファイル | 内容 |
| :--- | :--- |
| [docs/setup.md](./docs/setup.md) | VM 環境構築・使用ツールのセットアップ記録 |
| [docs/experiments.md](./docs/experiments.md) | 全章を通した検証履歴（時系列一覧） |
| [01-process-thread/](./01-process-thread/) | プロセス・スレッド（`fork`/`exec`、コンテキストスイッチ、マルチスレッド） |
| [02-memory/](./02-memory/) | メモリ管理（仮想メモリ、ページフォルト、スタック/ヒープ、`/proc` 観察） |
| [03-cpu-arch/](./03-cpu-arch/) | CPU・コンピュータアーキテクチャ（マルチコア並列実行、CPU キャッシュ、負荷計測） |
| [04-network/](./04-network/) | ネットワーク（ソケット通信、TCP 挙動、Linux ネットワークスタック観察） |
| [05-container-infra/](./05-container-infra/) | コンテナ・インフラ連携（namespace、cgroups、Docker、nginx のプロセスモデル） |

## 進捗

- [x] STEP 1: Linux 環境の構築 ([docs/setup.md](./docs/setup.md))
- [ ] STEP 2: プロセス・スレッド ([01-process-thread/](./01-process-thread/))
- [ ] STEP 3: メモリ管理 ([02-memory/](./02-memory/))
- [ ] STEP 4: CPU・コンピュータアーキテクチャ ([03-cpu-arch/](./03-cpu-arch/))
- [ ] STEP 5: ネットワーク ([04-network/](./04-network/))
- [ ] STEP 6: コンテナ・インフラ連携 ([05-container-infra/](./05-container-infra/))

個別の検証履歴は [docs/experiments.md](./docs/experiments.md) を参照。

## 主な学び・まとめ

<!-- 検証を進めていく中で得られた代表的な気づきを随時追記 -->

- 

## 参考資料

- 『試して理解 Linuxのしくみ』（武内覚 著）
- [Linux man-pages (man7.org)](https://man7.org/linux/man-pages/)
