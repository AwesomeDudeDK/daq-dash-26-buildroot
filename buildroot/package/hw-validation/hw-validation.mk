################################################################################
#
# hw-validation
#
################################################################################

HW_VALIDATION_VERSION = local
# Fallback keeps the site defined when the package is disabled (e.g. nfr26_defconfig)
HW_VALIDATION_SITE = $(or $(call qstrip,$(BR2_PACKAGE_HW_VALIDATION_SRC_DIR)),$(HOME)/Projects/hardware_validation)
HW_VALIDATION_SITE_METHOD = local
HW_VALIDATION_DEPENDENCIES = libgpiod2 host-pkgconf

$(eval $(cmake-package))
