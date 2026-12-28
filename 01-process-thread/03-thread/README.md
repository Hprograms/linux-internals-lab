# 03-thread: `pthread_create()` によるスレッド生成とプロセスとの違いの観察

## 検証の目的

POSIX スレッド（`pthread_create()` / `pthread_join()`）を使って子スレッドを生成し、`01-fork`（プロセス生成）と対比しながら以下を観察する。

- スレッド間でグローバル変数 `x` の値とメモリアドレスが共有されるか
- メインスレッドと子スレッドで PID (`getpid()`) と TID (`gettid()`) がどう変わるか
- `strace` で確認したとき、カーネルへ呼ばれるシステムコールが `fork()` とどう違うか

## 実行前の仮説

- プロセスの中にスレッドが存在するため、どのスレッドから見ても共有リソース（グローバル変数 `x`）の値もアドレスも一致するはず。
- `PID` はどのスレッドから見ても不変だが、`TID` はスレッドごとに異なるはず。

## 実験コード

- ソースコード: [thread.c](./thread.c)

処理の流れ：
1. グローバル変数 `int x = 100;` を定義する。
2. `main()`（メインスレッド）から `pthread_create()` で子スレッド `worker` を生成し、`pthread_join()` で終了を待つ。
3. 子スレッド `worker` は `x = 200;` に書き換えたうえで、`getpid()`・`gettid()`・`x`・`&x` を出力する。
4. メインスレッドも子スレッド終了後に `getpid()`・`gettid()`・`x`・`&x` を出力する。

## 実行環境・コマンド

- 環境: Debian 13.8 (`6.12.122+deb13-amd64`) on VirtualBox (`debian-lab` / 4 vCPU / 4096 MB)

```bash
gcc -Wall -Wextra -pthread thread.c -o thread.out
./thread.out

# スレッド生成時のシステムコールとフラグを観察
strace -f -e trace=clone,clone3 ./thread.out
```

## 観察結果

### 1. 通常実行（`./thread.out`）

```text
Child thread: PID = 1640. TID = 1641. x = 200. &x = 0x55b8ebf12040.
Child thread: PID = 1640. TID = 1640. x = 200. &x = 0x55b8ebf12040.
```
*(※2 行目がメインスレッドの出力。実行後に [thread.c](./thread.c) のラベルを `Main thread:` へ修正済み)*

- 子スレッドが `x = 200` に書き換えたあと、メインスレッドから見た `x` も **`200`** になっており、`&x` も **`0x55b8ebf12040`** で完全に一致した。
- `PID` は両スレッドともに **`1640`** で同じだが、`TID` はメインスレッドが **`1640`**（`PID == TID`）、子スレッドが **`1641`** と異なっていた。

### 2. `strace` によるシステムコール観察

```text
clone3({flags=CLONE_VM|CLONE_FS|CLONE_FILES|CLONE_SIGHAND|CLONE_THREAD|CLONE_SYSVSEM|CLONE_SETTLS|CLONE_PARENT_SETTID|CLONE_CHILD_CLEARTID,
        child_tid=0x7fbd542bd990, parent_tid=0x7fbd542bd990, exit_signal=0,
        stack=0x7fbd53abd000, stack_size=0x7fff80, tls=0x7fbd542bd6c0}
       => {parent_tid=[1722]}, 88) = 1722
Child thread: PID = 1721. TID = 1722. x = 200. &x = 0x55dede08a040.
[pid  1722] +++ exited with 0 +++
Child thread: PID = 1721. TID = 1721. x = 200. &x = 0x55dede08a040.
+++ exited with 0 +++
```

## 考察

### 1. `01-fork`（プロセス）と `03-thread`（スレッド）の比較

| 比較項目 | `01-fork`（プロセス） | `03-thread`（スレッド） |
| :--- | :--- | :--- |
| 変数 `x` の値（子で `200` に変更後） | 子 `200` / 親 **`100`**（独立） | 子 `200` / メイン **`200`**（共有） |
| `&x` の配置領域 | `0x7ffd...`（スタック：ローカル変数） | `0x55de...`（データ領域：グローバル変数） |
| PID | 親子で別（例：`2912` / `2913`） | 同一（例：`1721` / `1721`） |
| TID | 各プロセス固有 | スレッドごとに別（`1721` / `1722`） |
| `strace` のシステムコール | `clone`（`CLONE_VM` なし） | `clone3`（`CLONE_VM`・`CLONE_THREAD` あり） |

### 2. Linux カーネルにおけるプロセスとスレッドの正体
- `strace` 上で子スレッド（TID `1722`）が `[pid 1722]` と表示されるのは、**Linux カーネル内部ではプロセスもスレッドも区別なく同じタスク（`task_struct`）として管理されている** ためである。
  - ユーザー空間の **TID** ＝ カーネル内部の **`pid`**（タスク固有の ID：`1721`, `1722`）
  - ユーザー空間の **PID** ＝ カーネル内部の **`tgid`**（Thread Group ID＝同じプロセスに属するスレッド群の代表 ID：`1721`）
- `fork()` と `pthread_create()` の本質的な違いは、**`clone` / `clone3` システムコールに渡すフラグの違い** である：
  - `CLONE_VM`: 仮想メモリ空間を共有する（`x = 200` が共有された理由）
  - `CLONE_FILES`: ファイルディスクリプタ（標準出力やソケット等）を共有する
  - `CLONE_THREAD`: 同じスレッドグループ（同一 PID）に所属させる

### 3. `clone3` の引数から見えたスレッド専用スタックと TID 格納先
- `stack=0x7fbd53abd000, stack_size=0x7fff80`（約 8MB）は、glibc が子スレッド専用に確保したスタック領域の先頭アドレスとサイズであり、**データ・ヒープは共有しつつスタックはスレッドごとに独立して持つ** 構造が `strace` 上でも直接確認できた。
- `child_tid` と `parent_tid` が同じアドレス（`0x7fbd542bd990`）になっているのは、ID の数値そのものではなく、メモリ共有空間上でカーネルが新しい TID（`1722`）を書き込む宛先ポインタを指定しているためである（実行後に `parent_tid=[1722]` が書き込まれている）。

### 4. インフラ技術とのつながり
- マルチプロセス型（メモリ独立・障害が波及しにくい）とマルチスレッド型（メモリ共有・軽量で通信コストが低い反面、排他制御が必要）のトレードオフは、Web サーバー（nginx のマルチプロセス vs Apache のスレッドモデル等）や DB サーバーのアーキテクチャ設計に直結する。

## 学んだこと

- データ領域・ヒープ領域はプロセス全体で共有され、スタック領域（ローカル変数や引数。関数呼び出し時に確保され `return` 時に解放）は各スレッドが独立して持つこと。
- プロセスを起動すると自動でメインスレッドが 1 つ生成され、スレッドが 1 つのときは `PID == TID` になること。
- `pthread_t` はスレッドを表す型であり、`pthread_create()` は第 1 引数に生成したスレッド ID を格納し、戻り値（`int`）で成功（`0`）またはエラー番号を返すこと（`errno` ではなく戻り値でエラーを返す仕様）。
- C 言語の `型 *関数名(...)` はポインタ（メモリアドレス）を返す関数の宣言であること。

## 新たな疑問・次の検証へ

- **データ競合と排他制御**: 複数スレッドから同時に共有変数へ書き込み（例：`x++` を大量にループ）を行ったときに値が壊れる現象と、`pthread_mutex` による排他制御を観察する。
- **マルチスレッドと CPU コア・コンテキストスイッチ（`04-multithread-cpu`）**: スレッド数を変えて並列実行したときの処理時間やコンテキストスイッチ数を計測する。

## 参考資料

- [Linux man-pages (man7.org)](https://man7.org/linux/man-pages/)（`pthread_create(3)`, `pthread_join(3)`, `gettid(2)`, `clone(2)`, `pthreads(7)`）
