# Prebuilt kernel 6.12

`Image.gz-dtb` is the Android Common Kernel 6.12 of
github.com/moto-sdm660/android_kernel_google_common-6.12, branch `master`,
commit 3bd5a9e4e281 (Linux 6.12.96-4k-g3bd5a9e4e281), plus the payton dtb
(`qcom/sdm630-motorola-payton.dtb`) appended.

sha256: 9d06eb05e229e09dc8830ce6c6171d3ecdd3c79af6a5c54506fcafcda534e7f9

Build:

    clang r614150 (prebuilts/clang/host/linux-x86/clang-r614150)
    make ARCH=arm64 LLVM=1 LLVM_IAS=1 gki_defconfig vendor/payton.config
    make ARCH=arm64 LLVM=1 LLVM_IAS=1 Image.gz qcom/sdm630-motorola-payton.dtb
    cat arch/arm64/boot/Image.gz arch/arm64/boot/dts/qcom/sdm630-motorola-payton.dtb > Image.gz-dtb

Commit the new file before building the ROM. A bring-up kernel (branch
`testing`, with the debug console) can be used without touching the tree:
set PAYTON_KERNEL_PREBUILT to its path and TARGET_PAYTON_KERNEL_DEBUG := true.
