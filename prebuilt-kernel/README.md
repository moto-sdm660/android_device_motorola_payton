# Prebuilt kernel 6.12

`Image.gz-dtb` is the Android Common Kernel 6.12 of
github.com/moto-sdm660/android_kernel_google_common-6.12, branch `master`,
commit a5ac2673991a (Linux 6.12.96-4k-ga5ac2673991a), plus the payton dtb
(`qcom/sdm630-motorola-payton.dtb`) appended.

sha256: c0dc731ddb1c507d3eb168b9a66c4d399d8fc98759cac6aa68bd3c07fbe3a97d

Build:

    clang r614150 (prebuilts/clang/host/linux-x86/clang-r614150)
    make ARCH=arm64 LLVM=1 LLVM_IAS=1 gki_defconfig vendor/payton.config
    make ARCH=arm64 LLVM=1 LLVM_IAS=1 Image.gz qcom/sdm630-motorola-payton.dtb
    cat arch/arm64/boot/Image.gz arch/arm64/boot/dts/qcom/sdm630-motorola-payton.dtb > Image.gz-dtb

Commit the new file before building the ROM. A bring-up kernel (branch
`testing`, with the debug console) can be used without touching the tree:
set PAYTON_KERNEL_PREBUILT to its path and TARGET_PAYTON_KERNEL_DEBUG := true.
