#include "mtb/graphics/adapter_capabilities.hpp"
#include <cassert>

using namespace mtb::graphics;

int main() {
    AdapterCapabilities cpu;
    cpu.api = Api::CpuReference;
    cpu.api_support = Support::Supported;
    assert(cpu.valid());
    assert(cpu.available());
    assert(!cpu.supports_ray_tracing());
    assert(supports_api(cpu, Api::CpuReference));

    AdapterCapabilities amd;
    amd.vendor_id = 0x1002;
    amd.device_id = 0x744C;
    amd.api = Api::DirectX12;
    amd.api_support = Support::Supported;
    amd.shader_model_support = Support::Supported;
    amd.ray_tracing_support = Support::Unknown;
    assert(amd.valid());
    assert(amd.available());
    assert(amd.supports_shaders());
    assert(!amd.supports_ray_tracing());
    assert(supports_api(amd, Api::DirectX12));
    assert(!supports_api(amd, Api::Vulkan));

    amd.ray_tracing_support = Support::Supported;
    assert(amd.supports_ray_tracing());
    amd.software_adapter = true;
    assert(!amd.available());
    assert(!amd.supports_ray_tracing());

    amd.software_adapter = false;
    amd.api_support = Support::Unsupported;
    assert(amd.valid());
    assert(!amd.available());

    amd.api_support = Support::Unknown;
    assert(!amd.valid());
    return 0;
}
