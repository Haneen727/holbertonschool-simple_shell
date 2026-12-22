<h1 align="center">🐚 hsh — Simple Shell</h1>

<p align="center"><i>You type. It listens. The kernel works.</i></p>

<p align="center">
  <img src="https://img.shields.io/badge/language-C-blue" alt="C">
  <img src="https://img.shields.io/badge/standard-gnu89-orange" alt="gnu89">
  <img src="https://img.shields.io/badge/platform-Ubuntu%2020.04-E95420" alt="Ubuntu">
  <img src="https://img.shields.io/badge/style-Betty-green" alt="Betty">
</p>

---

## 📚 Table of Contents

[The Story](#-the-story) · [How It Works](#-how-it-works) · [Getting Started](#-getting-started) · [Usage](#-usage) · [Errors](#-errors) · [Concepts](#-key-concepts) · [Authors](#-authors)

## 📜 The Story

In the Unix world, the **kernel** is the engine, but you never talk to it directly. The **shell** is the translator between you and it.

**hsh** is our own version of that translator, inspired by `/bin/sh` and by Ken Thompson, who wrote the first Unix shell. We built it to understand what really happens after you press **Enter**.

## ⚙️ How It Works

```mermaid
flowchart TD
    A([Start]) --> B[Show prompt]
    B --> C[Read line with getline]
    C -->|EOF| Z([Exit])
    C --> D[Split into arguments]
    D --> E{Built-in?}
    E -->|Yes| F[Run it inside the shell]
    E -->|No| G[Find program in PATH]
    G -->|Not found| H[Print error]
    G -->|Found| I[fork]
    I --> J[Child: execve]
    I --> K[Parent: waitpid]
    F --> B
    H --> B
    K --> B
```

**Why fork?** `execve` replaces the running program. Without a child process, the shell would disappear after the first command.

## 🚀 Getting Started

```bash
git clone https://github.com/Haneen727/holbertonschool-simple_shell.git
cd holbertonschool-simple_shell
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## 🎮 Usage

**Interactive mode:** the shell shows a prompt and waits for you.

```
$ ./hsh
($) /bin/echo Hello
Hello
($) exit
$
```

**Non-interactive mode:** commands come from a pipe or a file.

```bash
echo "/bin/ls" | ./hsh
cat commands.txt | ./hsh
```

### 🧰 Built-ins

| Command | What it does | Why built-in? |
|---------|--------------|---------------|
| `exit` | Leaves the shell | A child cannot close its parent |
| `env` | Prints environment variables | The shell already holds them |

Press `Ctrl+D` to send **EOF** and leave.

## 🚨 Errors

Errors look like the ones from `sh`:

```
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

The format is `shell name: line number: command: message`.

## 🧠 Key Concepts

| Concept | In simple words |
|---------|-----------------|
| **PID / PPID** | ID of a process / ID of its parent |
| **System call** | A request from a program to the kernel |
| **PATH** | List of folders where the shell looks for programs |
| **Environment** | Variables passed to every program |

## 📖 Manual

```bash
man ./man_1_simple_shell
```

## 👥 Authors

| Name | Role |
|------|------|
| **Haneen** ([@Haneen727](https://github.com/Haneen727)) | Developer |
| **Tariq** | Developer |

---

<p align="center">Made with ☕, teamwork and a lot of <code>man</code> pages</p>
