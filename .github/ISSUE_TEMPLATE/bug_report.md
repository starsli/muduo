---
name: Bug report
about: Create a report to help us improve
title: ''
labels: ''
assignees: ''

---

DELETE FROM HERE TO LINE 18 BEFORE OPEN AN ISSUE.（提交 issue 前，请删除从这里到第 18 行的内容。）

GitHub issues are for tracking bugs, not for general discussing like a forum.（GitHub issues 用于追踪 bug，而不是像论坛那样进行一般性讨论。）

If you have a general question to ask, use GitHub discussions:（如果有一般性疑问需要提问，请使用 GitHub 讨论区：）

https://github.com/chenshuo/muduo/discussions

When filing an issue of muduo, please provide a [SSCCE](http://sscce.org):（提交 muduo 的 issue 时，请提供一个 SSCCE：）
Short, Self Contained, Correct (Compilable), Example.（即：简短、自包含、正确（可编译）的示例。）

If you can't compile muduo, make sure you install `cmake` and `boost` from the
official package repository, e.g. `apt` or `yum`, before opening a bug.
Don't open a bug if you installed boost from a third-party source or
downloaded it by yourself, and couldn't compile muduo, thank you.（如果你无法编译 muduo，请在提交 bug 之前确认已从官方软件源（如 `apt` 或 `yum`）安装 `cmake` 和 `boost`。如果你从第三方来源安装或自行下载了 boost 而无法编译 muduo，请不要提交 bug，谢谢。）

Also specify the exact environment where the issue occurs:（另外请说明问题发生时的确切环境：）

## Linux distro and version? x86 or ARM? 32-bit or 64-bit?（Linux 发行版及版本？x86 还是 ARM？32 位还是 64 位？）

## Branch (cpp98/cpp11/cpp17) and version of muduo?（分支（cpp98/cpp11/cpp17）及 muduo 版本？）

## Version of cmake, gcc and boost? (If not from distro.)（cmake、gcc 和 boost 的版本？（若非来自发行版软件源。））
