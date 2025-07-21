include $(TOPDIR)/rules.mk

PKG_NAME:=ESP-UBUS
PKG_RELEASE:=1
PKG_VERSION:=1.0.0

PKG_BUILD_DIR := $(BUILD_DIR)/$(PKG_NAME)

include $(INCLUDE_DIR)/package.mk

define Package/ESP-UBUS
	CATEGORY:=Base system
	TITLE:=ESP-UBUS
	DEPENDS:= +libubus +libubox +libblobmsg-json +libserialport +cJSON
endef

define Package/ESP-UBUS/description
	App package for monotoring and sending device data
endef

define Package/ESP-UBUS/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_DIR) $(1)/etc/init.d
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/ESP-UBUS $(1)/usr/bin
	$(INSTALL_BIN) ./files/esp_ubus.init $(1)/etc/init.d/esp_ubus


endef

$(eval $(call BuildPackage,ESP-UBUS))