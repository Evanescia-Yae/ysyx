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

3. GitHub仓库链接：[configs](https://github.com/Evanescia-Yae/configs)

### ssh
步骤如下：

1. 使用`vmm + qemu/kvm`安装`debian13`虚拟机，网卡配置使用NAT模式，在安装`debian13`时要勾选`install openssh server`
2. 进入虚拟机用`ip addr`查看ip，并填入宿主机的`.ssh/config`文件中，用户名与虚拟机中用户名对应
3. 运行`ssh-copy-id vm`把ssh公钥复制到虚拟机中，期间要输入虚拟机的密码
4. 现在即可在宿主机用`ssh username@ip`通过ssh连接到虚拟机，若虚拟机用`python3 -m http.server 8888`运行http服务器，在宿主机可访问`localhost:9999`查看虚拟机上文件，因为ssh配置中设置了端口转发
5. 通过修改虚拟机中`etc/ssh/sshd_config`文件，禁用密码认证与root登录并重启`ssh`服务后，再次使用`ssh`登录就不需要输入密码了
6. 尝试了`mosh`，需要在虚拟机与宿主机都安装`mosh`，然后通过`mosh username@ip`连接，测试断开虚拟机的网卡连接，宿主机会看到提示已掉线，如果恢复网卡连接，会话并不会中断，也不需要重新建立ssh连接

回答问题：`-f`参数的作用是让`ssh`在进行身份验证与连接建立之后转入后台运行，释放当前终端；`-N`的作用是不执行远程命令，只用于端口转发。两者结合起来可以实现后台端口的加密转发。`ssh -f -N -L 13306:192.168.1.100:3306 username@jump-domain`这行命令会将本地的`13306`端口映射到内网的`192.168.1.100:3306`，其中`username@jump-domain`作为跳板来转发流量

# Lecture 3
1. 已配置`lazyvim`与`vscodevim`
2. `vimgolf`挑战`Column wise pasting`：`11jqa11jd$11k$7a <Esc>pwq9@a21k10@akwhxelqbxk6@b`
3. 给`vscodium`配置了`clangd`扩展，可正常工作
4. 给`vscodium`安装了`Prettier`, `CodeSnap`, `indent-rainbow`扩展

# Lecture 4
1. 已有一定的`git`使用经验
2. 练习结果如下：
    1. 运行命令`git log --graph --decorate --format=medium --date=format-local:'%Y-%m-%d %H:%M:%S' --all`(设置alias成`git lg`)得到`missing-semester`的version history(部分)如下所示：
        ```
        *   commit 853e0ea91885a1a7e0843b2e26e8ccb85a8155a6 (HEAD -> master, origin/master, origin/HEAD)
        |\  Merge: adaebe3 2df4a16
        | | Author: Anish Athalye <me@anishathalye.com>
        | | Date:   2026-07-19 23:04:15
        | |
        | |     Merge branch 'tufailrizvi-debug/fixing_typo'
        | |
        | * commit 2df4a16c3cedc2c4448e0e7f5bd315f818bc8202
        |/  Author: tufail rizvi <tufail.rizvi@10xengineers.ai>
        |   Date:   2026-07-16 19:12:44
        |
        |       Fix typos in SSH-related documentation
        |
        *   commit adaebe333b3513437dca4d411a1aa70f4feb815b
        |\  Merge: 575bf9f de7ac78
        | | Author: Anish Athalye <me@anishathalye.com>
        | | Date:   2026-07-07 12:12:51
        | |
        | |     Merge branch 'ariuxklc/master'
        | |
        | * commit de7ac782d24a6c74e2976c1c063a99091aab54a1
        |/  Author: ariuxklc <ariuxklc@gmail.com>
        |   Date:   2026-07-06 15:48:33
        |
        |       Add Mongolian translation link
        |
        ```

    2. 运行命令`git lg README.md`(已设置alias)得到输出如下：
        ```
        ❯ git lg README.md
        * commit 49f676cc3a754529ceff846dc68d529feb747cc6
        | Author: Anish Athalye <me@anishathalye.com>
        | Date:   2026-04-26 02:01:42
        |
        |     Tweak text about license
        ```
        因此，最后一个修改`README.md`的人是Anish Athalye
    3. 使用`git blame _config.yml`输出每一行最后一次修改对应的commit，找到`collections:`对应的commit哈希值是`a88b4eac`，使用`git show a88b4eac`输出commit详细信息，发现commit message是"Redo lectures as a collection"
3. 运行`git-filter-repo --sensitive-data-removal --invert-paths --path PATH-TO-YOUR-FILE-WITH-SENSITIVE-DATA`从整个历史中移除某个文件。命令比较简单，也不需要做其他操作，只是远端有clone的话会更麻烦一些。
4. 运行`git stash`之后`git log`的输出如下：
    ```
    *   commit cb955f8e480b20c536ed20fe6ba5fe19f44c6e20 (refs/stash)
    |\  Merge: e6c1efa 9e1791f
    | | Author: cgy <guanyuchen.cs@gmail.com>
    | | Date:   2026-07-30 10:23:59
    | |
    | |     WIP on master: e6c1efa Merge branch 'tufailrizvi-debug/fixing_typo'
    | |
    | * commit 9e1791ffb7915ec3b03cb8a7c49c443c1e25c282
    |/  Author: cgy <guanyuchen.cs@gmail.com>
    |   Date:   2026-07-30 10:23:59
    |
    |       index on master: e6c1efa Merge branch 'tufailrizvi-debug/fixing_typo'
    |
    *   commit e6c1efa28ffda6c32922d14720b0dc5a7cacac00 (HEAD -> master)
    |\  Merge: 3cbe9b9 ec2808b
    | | Author: Anish Athalye <me@anishathalye.com>
    | | Date:   2026-07-19 23:04:15
    | |
    | |     Merge branch 'tufailrizvi-debug/fixing_typo'
    | |
    | * commit ec2808bc558a9bb26448bf6503d162db5060b013
    |/  Author: tufail rizvi <tufail.rizvi@10xengineers.ai>
    |   Date:   2026-07-16 19:12:44
    |
    |       Fix typos in SSH-related documentation
    ```
    可见刚刚运行`git stash`时尚未提交的更改已经被保存到两个特殊的commits，然后用一个`refs/stash`指针指向它。此时运行`git stash pop`之后，原本stash的修改被恢复到当前工作区了。这很适合用于开发进度需要被暂时中断的情境，因为它可以保存当前进度并且在之后随时恢复。
5. 已完成aliases的配置，并将`config`保存到`configs`仓库
6. 已完成全局ignore的配置并将`ignore`保存到`configs`仓库
7. 暂未找到typo
8. 已按照步骤完成合并分支练习，`git log`输出如下：
    ```
    *   commit 851b4b7455d1665b27f5e9cb8c4784a32081fd8e (HEAD -> main)
    |\  Merge: d0395bd 4aad3c2
    | | Author: cgy <guanyuchen.cs@gmail.com>
    | | Date:   2026-07-30 11:54:12
    | |
    | |     Merge branch 'sweet'
    | |
    | |     bring up two recipes together
    | |
    | * commit 4aad3c25be9a2bd2492eadaaa308304ebb5deb73 (sweet)
    | | Author: cgy <guanyuchen.cs@gmail.com>
    | | Date:   2026-07-30 11:52:01
    | |
    | |     feat: add sweet recipe
    | |
    * | commit d0395bd556d0829183ba16ffc8fc8c0a6feededf (salty)
    |/  Author: cgy <guanyuchen.cs@gmail.com>
    |   Date:   2026-07-30 11:50:37
    |
    |       feat: add salty recipe
    |
    * commit cb27f1cf5e10ea608f3c753388fe3fad1c5a7f9c
    Author: cgy <guanyuchen.cs@gmail.com>
    Date:   2026-07-30 11:49:16

        feat: add recipe
    ```
