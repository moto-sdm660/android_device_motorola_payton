# Prebuilt kernel 6.12

`Image.gz-dtb` is the Android Common Kernel 6.12 of
github.com/moto-sdm660/android_kernel_google_common-6.12 plus the payton dtb
(`qcom/sdm630-motorola-payton.dtb`) appended: branch `g90`, commit
c99c8d35be26 (Linux 6.12.96-4k), the g90 test boot image. On top of the
pre-alpha it has the tissot cross-port fixes, the PSCI OSI idle hierarchy
with the MPM (system power collapse), the RPM master stats, the CPU DDR
bandwidth vote, the KGSL CX/MX votes tied to the GPU power and the
smd-rpm drop of unused boot clock votes at sync_state.

sha256: 4adc51668a4cf0ac45e68e5f169aa48c0969c62ad87217bcea3ed95e65c8cafc

Build:

    clang r614150 (prebuilts/clang/host/linux-x86/clang-r614150)
    make ARCH=arm64 LLVM=1 LLVM_IAS=1 gki_defconfig vendor/payton.config
    make ARCH=arm64 LLVM=1 LLVM_IAS=1 Image.gz qcom/sdm630-motorola-payton.dtb
    cat arch/arm64/boot/Image.gz arch/arm64/boot/dts/qcom/sdm630-motorola-payton.dtb > Image.gz-dtb

Commit the new file before building the ROM. A bring-up kernel (branch
`testing`, with the debug console) can be used without touching the tree:
set PAYTON_KERNEL_PREBUILT to its path and TARGET_PAYTON_KERNEL_DEBUG := true.
