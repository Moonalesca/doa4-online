#include "render/doa4_native_provider.h"

#include "render/doa4_native_config.h"
#include "render/doa4_native_driver.h"

namespace doa4::native_render {

std::string_view Doa4NativeGraphicsProvider::GetName() const {
  return "doa4-native-graphics";
}

rex::Result<void> Doa4NativeGraphicsProvider::Connect(rex::IInterfaceFactory& factory) {
  (void)factory;
  return rex::Ok();
}

void Doa4NativeGraphicsProvider::Disconnect() {}

rex::Result<void> Doa4NativeGraphicsProvider::Init() {
  return rex::Ok();
}

void Doa4NativeGraphicsProvider::Shutdown() {}

rex::IInterface* Doa4NativeGraphicsProvider::QueryInterface(std::string_view name,
                                                            rex::u32 version) {
  return rex::FindModuleInterface<rex::IDriverModule>(*this, name, version);
}

std::span<const rex::DriverRegistration> Doa4NativeGraphicsProvider::GetDrivers() const {
  static constexpr rex::DriverRegistration kDrivers[] = {
      {rex::DriverType::kGraphics, kDriverName, rex::GraphicsFamily::kAny, &CreateDoa4NativeDriver},
  };
  return kDrivers;
}

}  // namespace doa4::native_render
