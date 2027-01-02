# 02-exec:  `execvp()` による子プロセス上書き

## 検証の目的

`fork()` で生成した子プロセスから `execvp()` を呼び出して別プログラム（`ps`）を実行し、実行前後で PID がどう変わるか、呼び出し元コードへ制御が戻るか、カーネル側でどのシステムコールが呼ばれているかを観察する。

## 実行前の仮説

- `execvp()` は子プロセスの中身を別プログラムで上書きするだけなので、子プロセスの PID は変わらないだろう。
- `execvp()` が成功すると元のプログラムは置き換わるため、直後に書いた `After:` の出力は実行されないはず。

## 実験コード

- ソースコード: [exec.c](./exec.c)

処理の流れ：
1. 親プロセスが `fork()` で子プロセスを生成する。
2. 子プロセス（`pid == 0`）側で実行前の PID / PPID を表示し、`execvp("ps", args)`（`ps -o pid,ppid,comm`）を呼び出す。直後に失敗確認用の `printf` と `perror("execvp")` を配置する。
3. 親プロセス側では `wait(NULL)` で子の終了を待ち、親自身の PID と子の PID を表示する。

## 実行環境・コマンド

- 環境: Debian 13.8 (`6.12.122+deb13-amd64`) on VirtualBox (`debian-lab` / 4 vCPU / 4096 MB)

```bash
gcc -Wall -Wextra exec.c -o exec.out
./exec.out

# システムコールの流れを観察
strace -f -e trace=process ./exec.out
```

## 観察結果

### 1. 通常実行（`./exec.out`）

```text
Before: Child PID is 2628. Parent PID is 2627.
    PID    PPID COMMAND
   1149     908 bash
   2627    1149 exec.out
   2628    2627 ps
Parent PID is 2627. Child PID is 2628.
```

- `Before:` で出力された子プロセス（PID `2628`、親 `2627`）は、`execvp()` 後も **同じ PID `2628`（PPID `2627`）のまま** で、実行プログラムだけが `exec.out` から `ps` に変わった。
- `execvp()` の直後に書いた `After:` は一切出力されなかった。
- `bash (1149)` → `exec.out (2627)` → `ps (2628)` というプロセスツリーも確認できた。

### 2. `strace` によるシステムコール観察（抜粋）

```text
execve("./exec.out", ["./exec.out"], ... /* 33 vars */) = 0
clone(child_stack=NULL, flags=CLONE_CHILD_CLEARTID|CLONE_CHILD_SETTID|SIGCHLD, ...) = 3063
[pid  3062] wait4(-1, <unfinished ...>
[pid  3063] execve("/home/<user>/.vscode-server/.../ps", ...) = -1 ENOENT (No such file or directory)
[pid  3063] execve("/usr/local/bin/ps", ...) = -1 ENOENT (No such file or directory)
[pid  3063] execve("/usr/bin/ps", ...) = 0
[pid  3063] exit_group(0)               = ?
<... wait4 resumed>NULL, 0, NULL)       = 3063
--- SIGCHLD {si_signo=SIGCHLD, si_code=CLD_EXITED, si_pid=3063, ...} ---
```

### 3. 追加実験：`args[0]` のみ `"fake_command"` に変更した場合

`execvp("ps", args)` の第 1 引数は `"ps"` のまま、`args[0]` だけを `"fake_command"` に変えて実行したところ、`/usr/bin/ps` はエラーにならず正常に実行された（`strace` でも `execve("/usr/bin/ps", ["fake_command", "-o", "pid,ppid,comm"], ...) = 0` を確認）。

## 考察

### 1. `execvp()` で PID が変わらず処理が戻らない理由
- 「プログラム（実行ファイル）」はディスク上の静的なファイルであり、「プロセス」は OS がそれをメモリに展開して管理している動的な実体である。
- `execvp()` は新しいプロセスを作るのではなく、既存のプロセス（PID `2628`）のメモリ領域を別の実行ファイル（`/usr/bin/ps`）で丸ごと置き換える。そのため PID は引き継がれ、成功時は元のコードに戻らず `After:` は実行されない。

### 2. `strace` から見えた裏側の動き
- **C の `fork()` はカーネル側では `clone()`**: Linux では `fork()` の実体は `clone()` システムコールとして実行されている。
- **`execvp()` の `p` は環境変数 `PATH` 検索**: glibc が `PATH` の先頭から順に `execve()` を試し、見つからないディレクトリは `-1 ENOENT` を返し、`/usr/bin/ps` で初めて `= 0`（成功）となっていた。
- **子プロセス終了通知**: 子が `exit_group(0)` で終了するとカーネルから親へ `SIGCHLD` が送られ、待機していた親の `wait4()` が再開される。

### 3. 第 1 引数と `args[0]`（`argv[0]`）が分かれている意味
- **第 1 引数（`file`）**: OS（カーネル / `PATH` 検索）に「どの実行ファイルをロードするか」を伝える。
- **`args[0]`（`argv[0]`）**: 起動されるプログラム自身に「どの名前で呼ばれたか」を伝える。
- これにより、以下の仕組みが実現できる：
  - **1 つのバイナリが `argv[0]` を見て振る舞いを切り替える**（例：Docker / Alpine Linux で使われる `busybox` は、`ls` や `grep` など複数のコマンドを 1 つの実行ファイルで処理し、`argv[0]` で動作を切り替えている。ログインシェルの `-bash` も同様）。
  - **エラーメッセージや `ps` のコマンドライン表示で人間が混乱しないようにする**（`main(int argc, char *argv[])` の慣例としても `argv[0]` がプログラム名、`argv[1]` 以降が引数という前提になっている）。

### 4. インフラ技術とのつながり
- Linux で新しいコマンドの起動が `fork()` と `exec()` の 2 段階に分かれているおかげで、`fork()` 後・`exec()` 前の隙間に子プロセスだけ設定変更を行える。
- シェルのリダイレクト（`>`）やパイプ（`|`）、さらに Docker がコンテナを `namespace` / `cgroup` に隔離してから内部プロセスを起動する仕組みもこの構造に基づいている。
- **コンテナを支える `namespace` と `cgroup` の役割**
  - **`namespace`**: プロセス空間（コンテナごとに独立した PID 1〜 を持つ）をはじめ、ネットワークやマウントなど「コンテナから見える空間」を隔離する仕組み。
  - **`cgroup`**: CPU・メモリ・ネットワーク・ブロック I/O など、コンテナが使用できるリソースの上限（スペック）を定義する仕組み。
- **コンテナにおける OOM（Out Of Memory）の発生メカニズム**
  - コンテナ内のプロセス群が `cgroup` で定義されたメモリ上限を超えると、カーネルは以下の順でメモリ確保を試みる：
    1. **ページキャッシュの解放**（クリーンなファイルキャッシュの破棄、および変更済みページのディスク書き戻し）
    2. **スワップアウト**（スワップが有効な場合、ヒープ・スタックなどの無名ページをディスクのスワップ領域へ退避）
    3. **OOM Killer の発動**（それでも上限に収まらない場合、メモリ消費量の大きいプロセスを強制終了してメモリを確保する）
  - このとき強制終了されたプロセスが、コンテナ内で **PID 1** として動いていたプロセスだった場合、コンテナ自体も停止する。
- **OOM 発生時のトラブルシューティングの流れ**
  1. 停止したコンテナを再起動し、サービスを復旧させる。
  2. メモリ使用量の推移やログから、アプリ側で **メモリリーク** が起きていないか確認する。
  3. リークなどの不具合がなく純粋な負荷増加によるものであれば、メモリ上限の引き上げ（**スケールアップ**）やコンテナ数の増加による負荷分散（**スケールアウト**）を検討する。
- また、nginx や PostgreSQL は `argv[0]` 領域の書き換えを応用し、`ps` 一覧で `master` / `worker` プロセスを分かりやすく表示している。

## 学んだこと

- `execvp(const char *file, char *const argv[])` の引数構成（第 1 引数で実行ファイルを指定し、第 2 引数で `NULL` 終端の引数配列を渡す）。
- `execvp()` を実行しても子プロセスの PID は変わらず、プロセスの中身が `exec.out` から `ps` へ置き換わること。
- プログラム（静的な実行ファイル）とプロセス（OS 上の動的な実行実体）の違い。
- `strace` では行頭のシステムコール名と行末の戻り値（`= 0` / `-1 ENOENT` など）を追うことで、`clone()`・`PATH` 探索・`SIGCHLD` の流れを把握できること。

## 新たな疑問・次の検証へ

- **スレッドとの比較（`03-process-vs-thread`）**: `fork()`（プロセス）と `pthread_create()`（スレッド）で、同じ変数 `x` の共有挙動や `strace` 上の `clone()` フラグの違いを比較する。
- **仮想メモリの観察（`02-memory`）**: プロセスごとのアドレス空間分離や Copy-on-Write を `/proc` で直接観察する。

## 参考資料

- [Linux man-pages (man7.org)](https://man7.org/linux/man-pages/)（`exec(3)`, `execve(2)`, `wait(2)`）
