# Prebuilt kernel 6.12

`Image.gz-dtb` is the Android Common Kernel 6.12 of
github.com/moto-sdm660/android_kernel_google_common-6.12 plus the payton dtb
(`qcom/sdm630-motorola-payton.dtb`) appended: branch `master`, commit
91ef831715e7 (Linux 6.12.96-4k). On top of the pre-alpha it has the tissot
cross-port fixes, the PSCI OSI idle hierarchy with the MPM (system power
collapse), the CPU retention states requested as standby, the domain states
held off during boot (cpuidle_psci_domain.hold_domain_states, released by
sdm660-common's zz-ack-cpuidle.rc), the RPM master stats, the CPU DDR
bandwidth vote, the KGSL CX/MX votes tied to the GPU power, the smd-rpm drop
of unused boot clock votes at sync_state, the CCI probe order fix, the
microSD I/O rail and the dwc3-qcom VBUS override restored on resume.

sha256: 96ec4cdfc09a3d3caf18e5fc6db1c00a258a61a38615e6179fac2a8a8e151f17

Build:

    clang r614150 (prebuilts/clang/host/linux-x86/clang-r614150)
    make ARCH=arm64 LLVM=1 LLVM_IAS=1 gki_defconfig vendor/payton.config
    make ARCH=arm64 LLVM=1 LLVM_IAS=1 Image.gz qcom/sdm630-motorola-payton.dtb
    cat arch/arm64/boot/Image.gz arch/arm64/boot/dts/qcom/sdm630-motorola-payton.dtb > Image.gz-dtb

Commit the new file before building the ROM. A bring-up kernel (branch
`testing`, with the debug console) can be used without touching the tree:
set PAYTON_KERNEL_PREBUILT to its path and TARGET_PAYTON_KERNEL_DEBUG := true.
