# 🐚 hsh: Simple Shell

```
  _         _
 | |__  ___| |__
 | '_ \/ __| '_ \
 | | | \__ \ | | |
 |_| |_|___/_| |_|

 ($) echo "Hello, World!"
```

> *A tiny shell with a big job: you type, it listens, the kernel works.*

A simple UNIX command line interpreter written in C.

## 🔄 Life of a Command

```
 📝 read  →  ✂️ split  →  👶 fork  →  🚀 execve  →  ⏳ wait  →  🔁 repeat
```

| Step | What happens | Tool |
|------|--------------|------|
| Read | Waits for your command | `getline` |
| Split | Cuts the line into words | `strtok` |
| Fork | Creates a child process | `fork` |
| Execute | The child becomes the program | `execve` |
| Wait | The parent waits for the child | `waitpid` |

## 🛠️ Build

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## 🎮 Play

**Interactive mode**

```
$ ./hsh
($) /bin/ls
($) exit
$
```

**Non-interactive mode**

```bash
echo "/bin/ls" | ./hsh
```

## 🧰 Built-ins

| Command | Description |
|---------|-------------|
| `exit` | Say goodbye and leave the shell |
| `env` | Print the current environment |

## 📖 Manual

```bash
man ./man_1_simple_shell
```

## 👩‍💻 Authors

- **Haneen727** · [GitHub](https://github.com/Haneen727)

See the [AUTHORS](AUTHORS) file.

---

<p align="center">Made with ☕ and a lot of <code>man</code> pages</p>
