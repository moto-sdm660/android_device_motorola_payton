# Bring-up builds: no ADB authentication prompt and ro.debuggable=1, so the
# adb that init starts is a rooted, unauthenticated one from the first boot.
# vendor/lineage/config/common.mk honours WITH_ADB_INSECURE; set it to false
# (or pass WITH_ADB_INSECURE=false) for a release build.
WITH_ADB_INSECURE ?= true

# Inherit some common Lineage stuff.
$(call inherit-product, $(SRC_TARGET_DIR)/product/core_64_bit.mk)
$(call inherit-product, vendor/lineage/config/common_full_phone.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/full_base_telephony.mk)

# Device
$(call inherit-product, device/motorola/payton/device.mk)

# Device identifiers
PRODUCT_BRAND := motorola
PRODUCT_DEVICE := payton
PRODUCT_MANUFACTURER := Motorola
PRODUCT_MODEL := Moto X4
PRODUCT_NAME := lineage_payton

PRODUCT_BUILD_PROP_OVERRIDES += \
    BuildDesc="payton-user 9 PPW29.69-40-4 4ca2a release-keys" \
    BuildFingerprint=motorola/payton/payton:9/PPW29.69-40-4/4ca2a:user/release-keys \
    DeviceProduct=payton
