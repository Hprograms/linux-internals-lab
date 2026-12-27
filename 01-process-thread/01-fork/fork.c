#include<stdio.h>
#include<signal.h>
#include<sys/wait.h>
#include<unistd.h>

/* メモ
# 仮説
- xは共有リソース？親も子もアクセスする場所はかわらない。
- 子プロセスがxの値を書き換えるため、親プロセスからxの値を確認すると、xの値は200になるはず

# 学んだこと
- forkで子プロセスを生成する
- getpid は自身のプロセスIDを、getppid は親プロセスIDをそれぞれ指す
- pid_t はプロセスを表す型。integerらしい（Arch linux参照：https://man.archlinux.org/man/core/man-pages/pid_t.3type.en）
*/

int main(void) {
    int x = 100;
    pid_t pid = fork();

    // 子プロセス生成失敗
    if(pid < 0) {
        perror("fork");
        return 1;
    }
    
    // 子プロセス
    if(pid == 0) {
        x = 200;
        printf("Child is %d. Parent is %d. x = %d, address of x is %p\n",
            getpid(), getppid(), x, (void *)&x);
        return 0;
    }

    // 親プロセス
    if(pid > 1) {
        // 子プロセスの処理を待つ
        wait(NULL);
        printf("Parent is %d. x = %d, address of x is %p\n", 
             getpid(), x, (void *)&x);
        return 0;
    }
}