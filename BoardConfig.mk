#
# Copyright (C) 2017 The LineageOS Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#

# Must set these before including common config
TARGET_BOARD_PLATFORM := sdm660
TARGET_BOOTLOADER_BOARD_NAME := SDM660

# Inherit from motorola sdm660-common
include device/motorola/sdm660-common/BoardConfigCommon.mk

DEVICE_PATH := device/motorola/payton

# A/B updater
AB_OTA_PARTITIONS += \
    boot \
    system \
    vendor

AB_OTA_UPDATER := true

# Assertions
TARGET_BOARD_INFO_FILE := $(DEVICE_PATH)/board-info.txt
TARGET_OTA_ASSERT_DEVICE := payton

# Display
TARGET_SCREEN_DENSITY := 420

# Graphics
TARGET_USES_VULKAN := true

# SELinux
BOARD_VENDOR_SEPOLICY_DIRS += $(DEVICE_PATH)/sepolicy/vendor

# Kernel
BOARD_KERNEL_CMDLINE += androidboot.boot_devices=soc/c0c4000.sdhci
ifeq ($(TARGET_KERNEL_ACK),true)
# Kernel 6.12 (Android Common Kernel)
TARGET_KERNEL_CONFIG += vendor/payton.config
BOARD_KERNEL_APPEND_DTBS := qcom/sdm630-motorola-payton.dtb
BOARD_VENDOR_SEPOLICY_DIRS += $(DEVICE_PATH)/sepolicy/ack
# A cold reset loses ramoops, and with it the reason of a crash
BOARD_KERNEL_CMDLINE += reboot=warm
# SELinux is enforcing; TARGET_PAYTON_PERMISSIVE := true boots permissive to
# collect denials
ifeq ($(TARGET_PAYTON_PERMISSIVE),true)
BOARD_KERNEL_CMDLINE += androidboot.selinux=permissive
endif
# TARGET_PAYTON_KERNEL_73 := true builds the 7.3 port instead of 6.12
ifeq ($(TARGET_PAYTON_KERNEL_73),true)
TARGET_KERNEL_SOURCE := kernel/motorola/sdm660-7.3
endif
ifeq ($(TARGET_PAYTON_KERNEL_DEBUG),true)
# Bring-up kernels (the kernel's "testing" branch). Every reset is warm and
# lands in the bootloader with ramoops intact: restart requests panic first
# (payton_panic_on_reboot), lockups, stalls and hung tasks panic, and the
# panic prints every CPU's backtrace (pseudo-NMI reaches a CPU stuck with
# interrupts off). kmsg and ramoops go to /data every second.
BOARD_KERNEL_CMDLINE += panic=5 payton_reset_to_bootloader=1 payton_dump_period=1
BOARD_KERNEL_CMDLINE += payton_panic_on_reboot=1 nmi_watchdog=panic softlockup_panic=1
BOARD_KERNEL_CMDLINE += sysctl.kernel.hung_task_panic=1 sysctl.kernel.panic_on_rcu_stall=1
BOARD_KERNEL_CMDLINE += workqueue.panic_on_stall=1 panic_sys_info=all_bt
BOARD_KERNEL_CMDLINE += sysctl.kernel.hung_task_all_cpu_backtrace=1 irqchip.gicv3_pseudo_nmi=1
# The pstore console only gets what is printed on the consoles
BOARD_KERNEL_CMDLINE += loglevel=7
endif
else
TARGET_KERNEL_CONFIG := \
    vendor/sdm660-perf_defconfig \
    vendor/ext_config/moto-sdm660.config \
    vendor/ext_config/payton.config

# Early kernel logs on the debug UART (BLSP1 UART2, gpio4/5, 115200 8N1).
# Off by default: a serial console slows down boot.
ifeq ($(TARGET_PAYTON_UART_LOG),true)
# The UART driver node is disabled in the DT (its console clock vote blocks
# XO shutdown), so keep the early console alive for the whole boot instead.
BOARD_KERNEL_CMDLINE += earlycon=msm_serial_dm,0xc170000 keep_bootcon
else
# Without any console= the kernel enables the first tty console that
# registers, which is the debug UART. console=null leaves init without a
# console and crashes it, so keep the UART but only print critical
# messages on consoles: at 115200 baud a full boot log storm stalls
# printk with interrupts off. The log buffer still keeps everything.
BOARD_KERNEL_CMDLINE += loglevel=3
endif
endif

# HIDL
DEVICE_MANIFEST_FILE += $(DEVICE_PATH)/payton_manifest.xml

# Partitions
BOARD_BOOTIMAGE_PARTITION_SIZE := 67108864
BOARD_SYSTEMIMAGE_PARTITION_SIZE := 4328521728
BOARD_VENDORIMAGE_PARTITION_SIZE := 603979776

# Power
TARGET_HAS_NO_WLAN_STATS := true

# Properties
TARGET_SYSTEM_EXT_PROP += $(DEVICE_PATH)/system_ext.prop
TARGET_VENDOR_PROP += $(DEVICE_PATH)/vendor.prop

# RIL
ENABLE_VENDOR_RIL_SERVICE := true

# inherit from the proprietary version
include vendor/motorola/payton/BoardConfigVendor.mk
