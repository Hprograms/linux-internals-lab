#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<unistd.h>

const long long TOTAL = 800000000LL;

/* メモ
# 仮説
- スレッドが増えるとその分、競合も発生しやすくなる。そのため、スレッド８よりもスレッド４の方が速いだろう。
- スレッドが増えれば、実行するスレッドの切り替え（コンテキストスイッチ）も頻繁になる。なので、スレッド８が一番コンテキストスイッチが発生するだろう。

# 学んだこと
- コンテキストスイッチ: 現在実行中のプロセス（スレッド）を中断し、実行状態を保存したうえで、別のプロセス（スレッド）の実行に切り替える仕組み。
- コマンドライン引数（参照：https://learn.microsoft.com/ja-jp/cpp/cpp/main-function-command-line-args?view=msvc-180#standard-command-line-arguments）
    - argc: argv で渡される引数の数
    - argv: ユーザーが入力するコマンドライン引数。
- malloc: 変数のメモリ動的確保。ヒープ領域に該当。必ず`free`を実行しメモリ領域を解放する。
- cpu-migrations: 実行中のスレッドが別のCPUコアへ移行した回数。別コアへ移行すると元のコアにあったキャッシュデータを使えないため、キャッシュミスが発生する。
- スレッドがコア数を超えるとコンテキストスイッチが発生しやすくなる。
*/

void *worker(void *arg) {
    long long count = *(long long *)arg;
    volatile long long sum = 0;
    for (long long i = 0; i < count; i++) {
        sum += i;
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    // コマンドラインからスレッド数を入力する
    if(argc < 2) {
        printf("You should input number of threads\n");
        printf("For example: ./parallel.out 4\n");
        return 1;
    }
    int num_threads = atoi(argv[1]);

    // スレッド数は必ず1以上
    if (num_threads <= 0) {
        fprintf(stderr, "num_threads must be >= 1\n");
        return 1;
    }

    // threads 配列を動的に確保
    pthread_t *threads = malloc(sizeof(pthread_t) * num_threads);
    if (threads == NULL) {
        perror("malloc");
        return 1;
    }

    // スレッドごとに計算回数を分割する
    long long iterations = TOTAL / num_threads;

    // スレッド数に応じてスレッドを生成
    for(int i = 0; i < num_threads; i++){
        int ret = pthread_create(&threads[i], NULL, worker, &iterations);

        // スレッド生成失敗
        if (ret != 0) {
            fprintf(stderr, "pthread_create failed: %d\n", ret);
            free(threads);
            return 1;
        }
    }

    // 全スレッドの完了待ち
    for(int i = 0; i < num_threads; i++){
        pthread_join(threads[i], NULL);
    }

    free(threads);
    return 0;
}