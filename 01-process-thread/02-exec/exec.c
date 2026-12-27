#include<stdio.h>
#include<sys/wait.h>
#include<unistd.h>

/* メモ
# 仮説
- 子プロセスの中身をexecvp() で更新するだけだから、子プロセスIDは変わらないだろう。

# 学んだこと
- コンパイルして生成した実行ファイルそのものがプロセスである
- execvp(const char *file, char *const argv[]);
    - 第１引数：使いたいコマンド名を指定（OSに知らせるため）
    - 第２引数：実際のコマンドを配列で書く。
- execvp() を実行しても子プロセスIDは変わらない。
- execvp() により、子プロセスはexec.out を実行するプロセスであったが、psコマンドを実行するプロセスに変わった。
*/

int main(void) {
    // 子プロセス生成
    // pid に子プロセスIDが代入される
    pid_t pid = fork();

    // 子プロセス生成失敗
    if(pid < 0) {
        perror("fork");
        return 1;
    }

    // 子プロセス
    if(pid == 0) {
        printf("Before: Child PID is %d. Parent PID is %d.\n", getpid(), getppid());

        // 子プロセスの上書き
        char *args[] = {"ps", "-o", "pid,ppid,comm", NULL};
        execvp("ps", args);
        
        // exec() でプロセスの中身が変われば下記は実行されない
        printf("After: Child PID is %d. Parent PID is %d.\n", getpid(), getppid());
        perror("execvp");
        return 1;
    }
    // 親プロセス
    else {
        // 子プロセス待ち
        wait(NULL);
        printf("Parent PID is %d. Child PID is %d.\n", getpid(), pid);
    }
    return 0;
}