# 移植跟踪文档（Port tracking / hand-off）

> **这是给 AI 自己看的记忆文件**（工作区根目录，每次会话都会读）。不是给外人的介绍文档 ——
> 对外的那份在仓库里是 `a3080499571-cell/AArchX-Android` 的 `docs/TRACKING.md`（同内容，可公开）。
> 每次做完实质性工作，**两份都更新**（先改这里，再同步到仓库）。
>
> 最后更新：2026-12-30（里程碑 126）

## 0. 一句话

把 **AArchX**（mont127/AArchX，x86-64 → arm64 翻译器，LGPL-2.1）移植到 **Android arm64**：
翻译核照搬 AArchX（decoder / interp / JIT / Mach-O loader / Darwin syscall / tcache），
加一层 Android 侧实现（`android_*.c`）。本仓库就是这次移植的**上游**。

## 1. 仓库地图

| 仓库 | 分支 | 作用 | 现状 |
|---|---|---|---|
| `a3080499571-cell/AArchX-Android` | `main` | **本仓库**：AArchX 安卓移植项目（源码 + 文档） | 公开，LGPL-2.1，head `b9754f9ae06e` |
| `mont127/AArchX` | `main` | AArchX 原版（上游上游） | LGPL-2.1 |
| `a3080499571-cell/AArchX` | `android-port` (`2f01d97673c3`) | 移植时的开发分支（297 commits） | 本仓库的内容来源 |
| `K1rAQu/Machlator` | `main` (`b07f960`) | 作者把它接了 Machlator 平台层 | 我们提了 PR #268 / #271 / #274（都 open） |
| `a3080499571-cell/machlator-x86-master` | `main` | 私有主仓库：`docs/PROGRESS.md`（里程碑 1–117）、`SOURCES.md` | 私有 |
| `a3080499571-cell/machlator-x86-docs` | `main` (`537c74ee3477`) | 旧的公开文档仓库（Machlator 视角） | 现在只作历史存档 |

**许可**：AArchX 是 LGPL-2.1-or-later。本移植是它的修改版，同许可。
- `LICENSE` = AArchX 原版（LGPL-2.1）
- `THIRD_PARTY_NOTICES.md` = 16 个被改的 AArchX 文件 + 新增文件清单（compare API 数：+297 / 16 modified / 284 added）
- `NOTICE` = 来源、修改声明、源码可得性
- 被改的 16 个 AArchX 文件顶部各有一条 "Android port of AArchX … Changed for non-Apple targets" 声明（LGPL §2(a)）
- `docs/android.md` = 移植说明（Android 层文件表、shim、syscall、ABI、ObjC、构建、测试）
- `docs/android-status.md` = Phase 1 的逐文件状态（里程碑 1–35 的详细记录）
- `docs/android-strip-list.md` = 从 AArchX 剥离时"留/丢"的清单

## 2. 已经做了什么（里程碑）

| # | 内容 | 状态 |
|---|---|---|
| 1–35 | Phase 1：Android 编译通过（`android_compat.h`）、NDK/bionic、`libocerz.so` 链接；x86_64 Mach-O 加载 + 执行；syscall（文件/目录/网络/信号/线程/时间/fcntl/ioctl/poll/kqueue→epoll、Mach trap）；TSO 三档；ABI 桥；导入绑定（间接符号表、chained fixups、classic rebase）；数据符号；`LC_LOAD_DYLIB`（@rpath + 递归依赖）；`LC_MAIN` 入口；commpage；C++ 静态构造器；签名层（类型推导/结构体/回调/变参/long double）；ObjC 消息桥（msgSend/super/stret/fpret/类注册/category/protocol/`+load`/block）；C++/ObjC 异常（Itanium unwinder）；磁盘翻译缓存 | ✅（细节见 `docs/android-status.md`） |
| 36–72 | 三端验证（本机 proot / 云端 arm64 CI / VMOS Android 15 真机）；BiNit 全量 1,687,916 条 FAIL 0；bintests 57/57；FOCACCIA 374 语料；diff64 1,623,601 条 DIFF 0；PSC 64 列、PSC 池泄漏修复、superblock 嵌套布局（默认关） | ✅ |
| 1（本仓库） | **建仓库**：android-port 全树 + LICENSE/NOTICE/THIRD_PARTY_NOTICES/docs/android.md/docs/android-status.md；剔除 `tests/unit/bin`(99MB)、`ocerz.zip`、`bench-out`；.gitignore 补构建产物 | ✅ 2026-12-30 |
| 10 | **Android unit runner + host_region_prot Linux 实现（PR #8 已合并，main `5cfcd579f34a`）**：`tests/run_unit_android.sh`（动态链接，因为静态链接 dladdr 恒失败 → is_guest_code 判错；skip 15 个 macOS-only + 3 个 Apple ABI 假设的）→ **17 pass, 0 fail, 19 skip**。**真修复**：`ocerz_host_region_prot()` 在非 Apple 改用 `/proc/self/maps`（原来调 `mach_vm_region` stub 返回 -1）→ `test_mem` 2728 checks 通过。 | ✅ 2026-12-30 |
| 9 | **docs/android.md 加 Embed API 一节；全量跑 tests/unit（36 个）找 bug** | ✅ 2026-12-30 |
| 9 | **回调路径微优化（PR #9 已合并，main `e2cae783bbb9`）**：① `pthread_threadid_np`/gettid 每回调一次 syscall（手机 146–180 ns）→ 改每线程缓存一次（`t_host_tid`，fork child 清）② `host_kport`（Android 恒 0）的两次 `g_cpus_lock` 往返 → 仅 kport 非零才做。手机交错 A/B（N=200000，4 对）：改前 444.5/459.6/464.8/521.4 ns，改后 393.4/354.5/381.0/342.2 ns → min 342 vs 445（≈ −23%）。8 个 unit 测试仍过。 | ✅ 2026-12-30 |
| 8 | **`aax_handle_fault` 真的接管（PR #7 已合并，main `08b2afaf50a1`）**：宿主自己 handler 收到 SIGSEGV/SIGBUS/SIGILL/SIGTRAP/SIGSYS 时，先调宿主 `fault` 钩子（返回 1=已处理），否则转给 core 的 handler（create 时捕获）；无 siginfo/ucontext 的调用只是探测、不进 core。新测试 `test_aax_embed_fault`。**4 件预备活全部完成（多 context 永久不做）**。 | ✅ 2026-12-30 |
| 7 | **IDENTITY 地址模式真实现（PR #6 已合并，main `c15c9e4e1d1e`）**：`aax_create(AAX_MODE_IDENTITY, lo, size)` → `ocerz_mem_init_identity_at(lo,size)`（guest==host、`ocerz_guest_base=0`）；补 TSO 默认（`jit_plain_mem=1`）。**修正 API 语义**：`aax_guest_map` = commit（`ocerz_map_fixed`）、`aax_guest_pages` = 改保护（`ocerz_protect`）；未 commit 的 identity 区间 protect 会返回 -6。新测试 `test_aax_embed_identity` 通过；10 个 unit 测试全过。 | ✅ 2026-12-30 |
| 6 | **log 钩子（PR #5 已合并，main `7789f121918e`）**：`types.h` 加 `ocerz_log_hook` + `ocerz_log_emit(level, fmt, ...)`，`OCERZ_LOG/TRACE/FATAL` 三个宏都走它（无钩子时回落 vfprintf stderr）；`globals.c` 实现；`aax_embed.c` 从 `aax_host_ops.log` 挂钩（`aax_set_host_ops` 可重设）。9 个 unit 测试全过，全部核心源可编译。**4 个钩子（log/protect/invalidate/fault）现在都真接上了**。 | ✅ 2026-12-30 |
| 5 | **host ops 钩子真接上（PR #4 已合并）**：`protect_guest_code`（`aax_guest_pages` 调）、`invalidate_host_code`（链到 `ocerz_engine_invalidate` 槽）、`fault`（新字段，链到 `ocerz_engine_fault` 槽；`aax_handle_fault` 直调同一钩子）。`aax_set_host_ops` 会重新挂槽。新测试 `test_aax_embed_hooks`，通过。**log 仍未路由**（core 的 `OCERZ_LOG` 走 `ocerz_stderr` 的 FILE，不是回调）→ 待办。main `991466458cf7` | ✅ 2026-12-30 |
| 4 | **最小 Embed API（PR #3 已合并）**：`include/ocerz/aax_embed.h` + `src/aax_embed.c` + `tests/unit/test_aax_embed.c`（AAX_ABI_VERSION 1）。**单例**（一个进程一个 context）+ 地址模式 ARENA/IDENTITY 由 create 选；15 个函数全是薄包装现有入口（mem_init/vm_init/install_handlers/map_fixed/protect/vm_call_abi/abi_callback_intern/jit_invalidate_*/android_bridge_register_*）。测试：create→map 一页 guest 代码（mov eax,42;ret）→aax_guest_call→rax=42→destroy；通过，其它 unit 测试仍过。main `3c759f07948a` | ✅ 2026-12-30 |
| 3 | **上游同步彩排第 1 步**：cherry-pick `mont127/AArchX dcc8f42`（x86 `enter` 指令：decode/interp/flags_live/jit，82 行）→ 干净应用，编过，7 个 unit 测试仍 OK → PR #2 合并，main `309d32aafb03` | ✅ 2026-12-30 |
| 2 | **PR #1（已合并）**：`69ad438` jit per-thread 单条块缓存（`ocerz_jit_step` 跳过 `cache_lookup` 哈希/桶链，带 key+`g_flush_gen`+`ocerz_jit_retire_count` 校验）；`d3699bb` abi 优化（`AbiShape.has_long_double` 缓存 `strchr('D')`；`OcerzGuestCall` 只清 gpr+xmm 112B 而非 288B） | ✅ main `b9754f9ae06e` |

## 3. 在 Machlator 那边提的 PR（作者 K1rAQu，都 open）

| PR | 内容 | CI |
|---|---|---|
| #268 | `tests/test_x86`: BiNit / diff64 / FOCACCIA 测试套件（作者的第一优先） | 4 项全绿 |
| #271 | `core_guest.c`: indirect call 1/2/3 目标计时（只测量） | 4 项全绿 |
| #274 | `jit.c`: per-thread 块缓存（同 `69ad438`） | 4 项全绿 |

作者要求：**小 PR，一个 PR 只做一件事**；测试数据不入库（`fetch_test_data.py` 抓取）；CI 先别动。

## 4. 性能测量（真机 Snapdragon 8 Elite / SM8750，vivo V2408A）

`core_test` 的 `speeds` 段（静态可执行，`adb push` 到 `/data/local/tmp` 跑）：

| 项 | 时间 |
|---|---|
| `a guest call`（guest 内部直接调） | 1.0–1.3 ns |
| `an indirect call` 1 / 2 / 3 目标 | 1.0–1.2 / 2.0–2.2 / 2.1 ns |
| 同上，`OCERZ_NO_PSC=1` | 2.0 / 2.5 / 2.8 ns |
| 同上，`OCERZ_NO_IND_WIDE=1` | 基本不变（32 项 per-site 够用） |
| `a call back`（host→guest 回调） | 43–57 ns（随 CPU 频率波动 40–68） |
| `a call of a host function` | 2.7–3.0 ns |
| `a message to a guest method` | 3.8–8.0 ns |

回调路径分解（同进程同核 min-of-5，本机 aarch64）：

| 段 | 时间 |
|---|---|
| `ocerz_jit_step`（ret 块，单步） | 16.7 ns |
| `ocerz_vm_call_abi`（直接调，ret 块） | 25–29 ns |
| trampoline v()（经 `abi_callback_dispatch`） | 31–35 ns |
| 跳过 `jump_set`（只量，不安全） | −3.7 ns |
| trampoline+dispatch 差 | 6–8 ns |

结论：**回调的 85% 在 `ocerz_vm_call_abi` 里**；`tier_budget`、`jit_thr()`、`g_flush_req`、两次 `t->frames` SEQ_CST 原子写、`trip_note` 这些固定开销还在。
JIT 块缓存 fast path 的收益在本机/手机上都在噪声内（52–54 ns 前后），**不是** `calls back` 2.78× 的解法。

## 5. 本地构建与测试（无 NDK 也能编）

本机是手机（proot Ubuntu 24.04，aarch64，8 核，无 NDK）。用 clang 交叉到 `aarch64-linux-gnu`：

```sh
CLANG=/opt/tools/llvm-18/bin/clang
$CLANG --target=aarch64-linux-gnu -march=armv8.2-a+lse+rcpc+crc -O2 -w -DNDEBUG -Iinclude -c src/<x>.c -o /tmp/apobj/<x>.o
```

- **核心源（26 个）**：`scripts/build-android.sh` 的 `SRCS` 列表
- `src/leaf.s` 与 `src/abicall.s` 是 Mach-O 汇编，先 `python3 tools/macho2elf.py src/leaf.s out.s` 再编译
- **glibc 缺 `funopen`/`TEMP_FAILURE_RETRY`**：以前用 `/tmp/coretest/compat.h`（临时文件，已丢）；要么重建：
  ```c
  #pragma once
  #define _GNU_SOURCE
  #include <errno.h>
  #include <stdio.h>
  #include <pthread.h>
  #ifndef TEMP_FAILURE_RETRY
  #define TEMP_FAILURE_RETRY(exp) ({ __typeof__(exp) _rc; do { _rc=(exp); } while(_rc==-1 && errno==EINTR); _rc; })
  #endif
  FILE *funopen(const void*, int(*)(void*,char*,int), int(*)(void*,const char*,int), int(*)(void*,long long,int), int(*)(void*));
  ```
  `compat.c` 里的 `funopen` 返回 `fopen("/dev/null","w")` 即可（只用于日志流）
- **`Dl_info` 冲突**：`android_compat.h` 自己 typedef `Dl_info`，与 glibc `dlfcn.h` 冲突 →
  `jit.c` / `cpu.c` / `vm.c` / `abi.c` **不要** `-include compat.h`（那 4 个直接 `-Iinclude` 编译就行）
- 链接：`$CLANG --target=aarch64-linux-gnu -free... -static $(ls /tmp/apobj/*.o) /tmp/apobj/<test>.o -lm -lpthread -o /tmp/ut_<test>`
- 已跑通的测试（7 个，用打过补丁的 jit.o/abi.o）：`test_jit_exit`、`test_jit_psc_invalidate`、`test_jit_rbp_plain`、`test_chain_concurrency`、`test_leaf`、`test_interp`、`test_decode`
- 跑不了的：`test_blocks`（缺 `Block.h`）、`test_cache`（缺 `ocerz_cache_*` 模块）、`test_shared_map`（13 项失败，**基线上也一样**，本地缺 macOS-only cache 模块）

### 手机端

`core_test`（2.56 MB 静态 aarch64 ELF）+ `core_guest`（16 KB x86-64）经 `adb push` 到 `/data/local/tmp`，直接执行：
```sh
adb -s 127.0.0.1:4673 push core_test /data/local/tmp/
adb -s 127.0.0.1:4673 shell "cd /data/local/tmp && ./core_test ./core_guest"      # 447 good, 0 bad
adb -s 127.0.0.1:4673 shell "cd /data/local/tmp && ./core_test ./core_guest 9"    # speeds 段
```

## 5b. 测试跑过的结果（2026-12-30，本机 aarch64 + clang aarch64-linux-gnu）

**CI 的 smoke 套件（照 `.github/workflows/android-compile.yml` 的 `linux-arm-run`）**：
- 编 `libocerz.so`（SRCS + leaf.s/abicall.s 转 ELF）
- **69 个 Android smoke 测试全过**（run_hello / test_tso ×3 / test_tso_mt ×2 / run_thr / test_bridge / test_imports / test_bulk / test_objc* / test_mmap / test_io / test_ptr2 / test_objc_forward / test_objc_sig / test_dylib_* / test_vararg / test_va1 / test_ld / test_objc_class / test_objc_cat / test_objc_load / test_objc_fpret / test_objc_superstret / test_initfunc / test_lcmain / test_commpage / test_mmapfile / test_dirent / test_socket / test_sig / test_syscalls2–15 / test_mmapwr / test_sysctl2 / test_kevent64 / test_machtrap / test_kqueue / test_rpath / test_objc_super / test_objc_stret / test_block / test_rebase_dylib / test_chained / test_objc_hostsig / test_exit_main / test_exc_term / test_exc_foreign / test_exc / test_multi_run / test_arg6 / test_tls / test_cache）
- 没跑：test_many_imports（要先 `ld64.lld` 构建 x86_many_imp）

**unit 测试（32 个，本地 glibc）**：
- 编译失败 12 个（缺 macOS 头：`mach/mach.h`、`mach-o/loader.h`、`Block.h`、`CoreGraphics`、`libkern/OSCacheControl.h`）→ 环境
- link 失败 3 个（缺 `ocerz_cache_dir`/`ocerz_ldt_install` → 这些模块不在 build-android.sh 的 SRCS 里）→ 环境
- 16 个通过；**5 个失败（在未打补丁的基线上一模一样，不是我们的回归）**：`test_callback`（34 checks fail，bank full 时 qsort 未排序）、`test_jit_hwtso`、`test_jit_order_transition`、`test_mem`（host_region_prot）、`test_shared_map`（13 checks fail）
- **CI 根本不跑 unit 测试**（grep 岗位里没有 `tests/unit`），所以这些失败不进 CI 结果

**embed 的新测试**：test_aax_embed / test_aax_embed_hooks / test_aax_embed_identity / test_aax_embed_fault 全过。

## 6. 关键决定（决策记录）

- **A vs B（2026-12-30）**：选 **A** —— 以现有 `android-port` 为基线，不立刻 merge 上游 `mont127/AArchX main` 的 85 个提交。
  理由：android-port 是成熟移植分支（297 commits、8 个 android 层、252 个测试文件）；上游 85 个提交主要是 m32/dyld/syscall/decode 的零碎修复（非性能大头），且改的正是 `jit.c`/`decode.c`/`interp.c`/`flags_live.c`，冲突面大、本地没 NDK 没法完整验 Android 测试。
  **B 的转法**：先确认本地能编 + 跑通 `tests/android/`，再逐个 cherry-pick 上游（优先 `decode/interp/flags` 的纯算法修复，`jit.c` 的重构性提交单独排期）。
- **不只做 Machlator**：作者把 x86 翻译接进了 Machlator 平台层；我们独立出 AArchX-Android 当自己的移植上游。
- **许可证**：沿用 LGPL-2.1（不改成 MIT）。

## 7. 下一步（待办）

**短期（A 路线）**
1. 继续优化回调路径：`ocerz_vm_call_abi` 里 `t->frames` 两次 SEQ_CST 原子写 → relaxed（要证明 flush 读的语义仍成立）；`g_flush_req`/`g_flush_gen` 的 SEQ_CST 读合并成一次 relaxed + acquire fence；`trip_note` 的 static 判断 → 全局布尔
2. ordered store 更便宜（作者说 X4 上 store 很贵，8 Elite 上 load/store 都免费）
3. 给 AArchX-Android 加 CI（`scripts/build-android.sh` 编译 + 测试）
4. 把旧 `machlator-x86-docs` 加一句指向新仓库

**中期（B 路线）**
5. 本地编通 android-port 树 → 跑 `tests/android/` 的大部分 → 逐个 cherry-pick 上游 85 提交

**还要留着的事**
- `PRIVATE_MEMORY_CONTEXT`（私有内存 relax）：作者说 later，主要帮 X4 类核
- 作者要的日志：Intel-only 游戏在手机上的日志
- 作者要的测试：BiNit / FOCACCIA / diff64 跑在 main 的翻译器上（PR #268 已提，等 review）

## 8. 踩过的坑（别再踩）

- **`strchr(notation,'D')`** 每次回调都跑 → 缓存进 `AbiShape.has_long_double`
- **`OcerzGuestCall` 288 B memset** → 只清 `gpr`+`xmm`（112 B）
- **间接调用基准被编译器 devirtualize**：`(*f)(i)` 里 f 是常量函数指针 → 0.0 ns。要 `static u64 (*volatile tbl[3])(u64)`
- **`micro.c`（weigh 版）参数传错 → 数据不可靠**，别用
- **手机频率波动大**：同一构建 `a call back` 40–68 ns 都见过；绝对值不可比，用同一次 run 内的比值
- **插桩会改结果**：在 `run()` 循环里加 `cntvct` 后间接调用 2.0 → 6.9 ns（整个 build 慢 3.5×）
- **`cntfrq_el0 = 19200000`**（1 tick = 52.08 ns），`cntvct_el0` 与 `clock_gettime` 校准过
- **数据集地址 0x6666_0000_0000 在 38/39 位 VA 设备映射不了**：要整块 arena 映射 + `ocerz_guest_base` 平移（不是逐窗口搬地址——会破坏 RIP 相对寻址）
- **`tests/unit/bin` 是 99 MB 的构建产物**，不要进仓库
- **`THIRD_PARTY_NOTICES` 的修改文件清单用 GitHub compare API 算**，别凭记忆列（当时凭记忆列错过 16 个）


## 附：tests/unit 全量跑的结果（2026-12-30，glibc aarch64 host，clang 交叉）

36 个 test_*.c → **14 pass / 5 fail / 12 编译失败 / 4 链接失败**（明细见仓库 `docs/unit-test-status.md`）。

- pass：4 个 aax_embed + chain_concurrency、corpus、decode×3、ext、interp、jit_exit、jit_psc_invalidate、jit_rbp_plain、leaf、sse
- **5 个 fail（`test_callback` 34、`test_mem` 5、`test_jit_hwtso`、`test_jit_order_transition`、`test_shared_map` 13）在基线 `a3c03b6` 上同样失败、计数一致 —— 非我们引入**；原因：`ocerz_abi_is_guest_code` 在 glibc 上把可执行文件当 guest（identity arena 落在 0x58xxxx）、`mach_vm_region` 是 stub、硬件 TSO 路径、ordered 转换、shared-map 的 Mach 路径
- 12 个编不过：macOS 头（mach/*、Block.h、libkern/OSCacheControl.h、CoreGraphics）
- 4 个链不上：缺 macOS-only 模块（ocerz_cache_*、ocerz_ldt_*）
- **没有发现新的真 bug**（即没有由 #2–#7 引入的回归）
