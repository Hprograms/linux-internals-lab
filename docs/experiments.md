# 検証履歴

各章で行った実験の時系列ログ。詳細は各レポートへのリンクを参照。

| 日付 | 章 | 実験 | 主な学び（一言） | レポート |
| :--- | :--- | :--- | :--- | :--- |
| 2026-12-27 | 01. プロセス・スレッド | `fork()` によるプロセス生成とメモリ空間の観察 | 同じ仮想アドレスでも親子で物理メモリは独立（CoW）、起動ごとの変化は ASLR | [01-fork](../01-process-thread/01-fork/) |
| 2026-12-28 | 01. プロセス・スレッド | `fork()` + `execvp()` による別プログラム実行の観察 | `execvp()` 後も PID は維持され実行イメージだけ置換。`PATH` 検索や `argv[0]` の役割を `strace` で確認 | [02-exec](../01-process-thread/02-exec/) |
| 2026-12-28 | 01. プロセス・スレッド | `pthread_create()` によるスレッド生成とプロセスとの違い | スレッドは `CLONE_VM`/`CLONE_THREAD` でメモリと PID を共有し、独立した TID とスタック（約 8MB）を持つことを `strace` で確認 | [03-thread](../01-process-thread/03-thread/) |
| 2026-12-28 | 01. プロセス・スレッド | マルチスレッド並列処理と CPU コア・コンテキストスイッチ計測 | 4 vCPU が並列度の上限となり、コア数超過で `context-switches`・`cpu-migrations` が増加することを `perf stat`（`-r 5`）で確認 | [04-multithread-cpu](../01-process-thread/04-multithread-cpu/) |
