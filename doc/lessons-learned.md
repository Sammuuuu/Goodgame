# STM32 开发复盘记录

每个坑掉一次就够了，记录在此，下次别再犯。

---

## 1. 启用 HAL 外设模块 = 改两个地方

**症状**: 编译通过但链接失败（`undefined reference`），或编译直接报 `unknown type name`

**根因**: CubeMX 只生成已用外设的代码。手动加新模块时：

| 步骤 | 文件 | 操作 |
|------|------|------|
| ① | `Core/Inc/stm32f1xx_hal_conf.h` | 取消注释 `#define HAL_XXX_MODULE_ENABLED` |
| ② | `cmake/stm32cubemx/CMakeLists.txt` | 添加 `stm32f1xx_hal_xxx.c` 到 target_sources |

**只改一个必炸**，两个都改才能过。

例子（I2C）：
```c
// hal_conf.h
#define HAL_I2C_MODULE_ENABLED    // ① 取消注释
```
```cmake
# cmake/stm32cubemx/CMakeLists.txt
../../Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_i2c.c   # ② 添加源文件
```

---

## 2. STM32F1 复用功能（AF_PP / AF_OD）必须开 AFIO 时钟

**症状**: 定时器 PWM 不输出、I2C 不工作、引脚电压不对

**根因**: STM32F1 系列使用 `GPIO_MODE_AF_PP` 或 `GPIO_MODE_AF_OD` 之前，必须先使能 AFIO 时钟。

```c
__HAL_RCC_AFIO_CLK_ENABLE();   // ← 这一行必须在 GPIO_Init 之前
```

---

## 3. Live Watch 找不到变量

**症状**: 调试时 Live Watch 面板搜索不到变量

**解决**: 三重保险

```c
// ① volatile 阻止编译器优化
// ② __attribute__((used)) 阻止链接器垃圾回收
// ③ 确保变量被代码"读取"（只写不读也会被优化）
volatile uint8_t var __attribute__((used)) = 0;
```

如果还不行，在 ELF 中确认：`arm-none-eabi-nm yyy.elf | grep var`

---

## 4. ST-LINK 连接问题排查顺序

**症状**: `Target no device found`, `DEV_CONNECT_ERR`

**排查**:
1. 先用 `STM32_Programmer_CLI -l STLINK` 看 ST-LINK 探针是否被 PC 识别
2. 如果探针识别到但 FW 版本为空 → ST-LINK 固件损坏，用 STLinkUpgrade 重刷
3. 检查 SWD 接线（SWDIO/SWCLK/GND 三根必须接）
4. 目标板必须独立供电（ST-LINK 3.3V 供电能力弱）
5. 按住板子复位键再试（芯片 SWD 被禁时有效）

---

## 5. OTG_FS_HOST 读内存错误（可忽略）

**症状**: `Failed to read peripheral OTG_FS_HOST: Error: readMemory failed @ 0x50000400`

**根因**: 调试器的 SVD 文件包含了 F103 没有的 OTG 外设寄存器

**处理**: 忽略，不影响任何功能。或者改用正确的 SVD 文件。

---

## 6. OLED I2C 地址

**常见值**:
| 7-bit 地址 | HAL 用地址（左移1位） | 说明 |
|------------|----------------------|------|
| `0x3C` | `0x78` | 90% 的 OLED |
| `0x3D` | `0x7A` | 少数模块 |

HAL 的 `HAL_I2C_Master_Transmit()` 等函数接受的是左移后的 8-bit 地址。

---

## 7. 编译前检查清单

- [ ] `hal_conf.h` 中模块宏已启用
- [ ] `cmake/stm32cubemx/CMakeLists.txt` 中 `.c` 文件已添加
- [ ] 用了复用引脚→`__HAL_RCC_AFIO_CLK_ENABLE()`
- [ ] `CMakeLists.txt` 根文件中已添加模块路径（include + source）

---

> 最后更新: 2026-06-10
