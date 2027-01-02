// In-process driver module registering the doa4_native graphics driver.
#pragma once

#include <span>
#include <string_view>

#include <rex/driver_module.h>
#include <rex/driver_registration.h>
#include <rex/module.h>
#include <rex/result.h>
#include <rex/types.h>

namespace doa4::native_render {

class Doa4NativeGraphicsProvider final : public rex::IModule, public rex::IDriverModule {
 public:
  REX_MODULE_SERVES(::rex::IDriverModule)

  std::string_view GetName() const override;
  [[nodiscard]] rex::Result<void> Connect(rex::IInterfaceFactory& factory) override;
  void Disconnect() override;
  [[nodiscard]] rex::Result<void> Init() override;
  void Shutdown() override;
  rex::IInterface* QueryInterface(std::string_view name, rex::u32 version) override;

  std::span<const rex::DriverRegistration> GetDrivers() const override;
};

}  // namespace doa4::native_render
