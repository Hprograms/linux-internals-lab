#define _GNU_SOURCE
#include<stdio.h>
#include<unistd.h>
#include<pthread.h>
/* メモ
# 仮説
- プロセスの中にスレッドが存在するわけだから、どのスレッドから見ても共有リソースの値もアドレスも一定。
- PIDはどのスレッドから見ても不変。TIDはスレッドごとに異なる。

# 学んだこと
- データ領域、ヒープ領域は共有リソース（プロセス全体）
- スタック領域は各スレッドが持っている。
- スタック領域はローカル変数や引数。関数呼び出し時に自動生成され、関数終了時（return）に自動解放される。
- pthread_t: スレッドの型
- スレッドが一つの場合、PID = TID
- プロセスを起動すると自動でスレッドも１つ起動する。
- 型 *(関数名): ポインタ（メモリアドレス）を返す関数。型はアドレス上にあるデータの型。
*/
int x = 100;

// 子スレッド
void *worker(void *arg) {
    (void)arg;
    x = 200;

    // 子スレッドから見たPID、xの値、xのアドレス
    printf("Child thread: PID = %d. TID = %d. x = %d. &x = %p.\n", getpid(), gettid(), x, (void *)&x);
    return NULL;
}

// メインスレッド
int main(void) {
    // スレッド宣言
    pthread_t child_thread;
    int ret = pthread_create(&child_thread, NULL, worker, NULL);

    // スレッド生成失敗
    if(ret != 0) {
        fprintf(stderr, "pthread_create failed: %d\n", ret);
        return 1;
    }

    // 子スレッド完了待ち
    pthread_join(child_thread, NULL);

    // メインスレッドから見たPID、xの値、xのアドレス
    printf("Main thread: PID = %d. TID = %d. x = %d. &x = %p.\n", getpid(), gettid(), x, (void *)&x);
    return 0;
}   