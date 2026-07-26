# Missing Semester
## Lecture 1
1. 使用zsh

2. `-l` 表示long，会输出更长的格式。第1个字符表示文件类型，后3*3个字符分别表示该文件的所有者、同组用户、组外用户的read, write, execute权限

3. glob是一种模式匹配语法，`*`表示一个或多个任意字符，`?`表示匹配任意一个字符，`[]`表示匹配括号内序列或集合的字符，`**`表示递归地匹配子目录

4. `'单引号'`表示字面量，不做任何语法解释；`"双引号"`表示将包裹内容视作一块，但是会进行转义、解析以及命令执行；`$'ANSI 引号'`表示字符串但是会将ANSI C中定义的控制符号转义

5. 分别重定向 `ls /nonexsistent /tmp 1> stdout.txt 2>stderr.txt` 重定向到同一文件 `ls /nonexsistent /tmp > one.txt 2>&1`

6. `cd /tmp/mydir || mkdir /tmp/mydir`仅在`cd`失败（即该目录不存在）时才创建该目录

7. 当前工作目录是shell中存储的一个变量，子进程无法影响，因此不能是独立程序

8. 脚本如下：

    ```bash
    #!/bin/bash
    if [[ -f $1 ]]; then
        echo "文件存在"
    else
        echo "文件不存在"
    fi
    ```

9. 如果没有`chmod`，shell会拒绝执行，告诉我这是一个unexecutable的file。`chmod +x`之后`check.sh`有了执行权限，因此可以执行。

10. 在`set`中加入`-x`之后，脚本会在执行每一个命令展开后的形式打印到`stderr`

    ```bash
    #!/bin/bash
    set -x
    USERINPUT=$1
    echo "user input is $USERINPUT"
    ```

    输出结果如下：

    ```fish
    ❯ ./set_test.sh in
    + USERINPUT=in
    + echo 'user input is in'
    ```

11. `cp notes.txt $(date +notes_%Y-%m-%d.txt)`

12. 修改脚本如下：

    ```bash
    #!/bin/bash
    set -euo pipefail

    # Start CPU stress in background
    stress --cpu 8 &
    STRESS_PID=$!

    # Setup log file
    LOGFILE="test_runs_$(date +%s).log"
    echo "Logging to $LOGFILE"

    # Run tests until one fails
    RUN=1
    while $@ >"$LOGFILE" 2>&1; do
      echo "Run $RUN passed"
      ((RUN++))
    done

    # Cleanup and report
    kill $STRESS_PID
    echo "Test failed on run $RUN"
    echo "Last 20 lines of output:"
    tail -n 20 "$LOGFILE"
    echo "Full log: $LOGFILE"
    ```

13. `find -type f | awk -F'.' 'NF>1 {print $NF}' | sort | uniq -c | sort -nr | head -5`

14. `find ~ -name '*.sh' -type f -print0 | xargs -0 wc -l`

15. `curl -s https://missing.csail.mit.edu/ | grep -E '<a href="/2026/[-a-z]*/">'`

16. `jq '.[] | select(.version > 6) | .name' 64KB.json`

17. `awk '$2 > 100 {tmp = $1; $1 = $2; $2 = tmp; print}'`

18. 第一行命令`ssh`让服务器执行`journalctl`命令获得日志；然后管道给`sed`，用一段正则表达式进行匹配`.*Disconnected from .* user (.*) [^ ]+ port.*`，`.*`匹配任意字符出现任意次数，`(.*)`抓取了`user `后面的用户名，遇到空格即停止匹配，然后匹配`[^ ]+`一个或多个非空格字符，最后匹配完`port`和后面的字符，`sed`用`s/RegEx/\1`将匹配到的字符串替换成抓取的用户名；然后管道给`sort`按字符字典递增排序和`uniq -c`统计每个user出现次数；然后管道给`sort`，参数`-n`指定按数值排序，`-k1,1`指定以第一列为依据；最后用`tail`只输出前10行，也就是出现top10的用户；最后用`awk`选择第二列即用户名输出并管道给`paste`以','分隔合并成单行输出。

    ```fish
    ❯ history | awk '{print $3}' | grep -E '^[a-z-]+$' | sort | uniq -c | sort -rnk1,1 | head -5
        55 git
        35 paru
        30 sudo
        29 echo
        29 cd
    ```
  
## Lecture2
### 参数与 Globs
1. 可创建名称为`-file`的文件，可用`rm ./-file`将它删除

2. `ls -lh --sort=time --color`

3. 前者字符串不用`''`包裹，后者则需要

### 环境变量
1. 函数如下：
    ```bash
    marco() {
        hiraishin=$(pwd)
    }
    polo() {
        cd $hiraishin
    }
    ```

### 返回码
1. 脚本如下：
    ```bash
    #!/bin/bash

    count=0
    status=0
    while true; do
        bash ./return_code.sh >return_code_stdout 2>return_code_stderr
        status=$?
        count=$((count + 1))
        if [[ status -ne 0 ]]; then
            break
        fi
    done

    echo "失败了$count次"
    ```
    
### 信号与任务控制
1. 用到的命令：
    - `pgrep -af "sleep 10000"`
    - `pkill -f "sleep 10000"`

2. `wait $(sleep 60 | awk '{print $2}') && ls`

    函数如下：
    ```bash
    pidwait() {
        while kill -0 $1; do
            sleep 1
        done
        echo "进程结束"
    }
    ```
    
### 文件与权限
1. 函数如下：
    ```bash
    #!/bin/bash
    sortbytime() {
        fd . "$1" --type file | xargs ls -l --time-style="+%Y-%m-%d %H:%M" --sort=time | awk '{print $6, $7, $8}'
    }
    ```

### Aliases 与 Dotfiles
1. `alias dc="cd"`

2. 运行结果：
    ```fish
    ❯ history | awk '{print $3, $4}' | sort | uniq -c | sort -n | tail -n 10
      9 find ~
     10 git add
     10 git config
     10 journalctl -k
     12
     12 find -type
     14 curl -s
     15 history |
     18 git commit
     32 paru -S
    ```
    似乎没有必要加`alias`，没有用到很多很复杂的命令，`git`的`alias`在`.gitconfig`中配置了

3. GitHub仓库链接：[dotfiles](https://github.com/Evanescia-Yae/dotfiles)
