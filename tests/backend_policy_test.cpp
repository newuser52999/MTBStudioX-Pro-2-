#include "mtb/graphics/backend_policy.hpp"
#include <cassert>

using namespace mtb::graphics;

static AdapterCapabilities make(Api api, Support support, bool software=false) {
    AdapterCapabilities c;
    c.api=api; c.api_support=support; c.software_adapter=software;
    if(api!=Api::CpuReference){c.vendor_id=0x1002;c.device_id=1;}
    return c;
}
int main() {
    auto dx=make(Api::DirectX12,Support::Supported);
    auto vk=make(Api::Vulkan,Support::Supported);
    auto cpu=make(Api::CpuReference,Support::Supported);
    BackendPolicy p;
    p.preferred=Api::DirectX12;
    auto r=select_backend(p,&dx,&vk,&cpu);
    assert(r.valid()&&r.selected==Api::DirectX12&&r.status==SelectionStatus::SelectedPreferred);
    p.preferred=Api::Vulkan;
    r=select_backend(p,&dx,&vk,&cpu);
    assert(r.valid()&&r.selected==Api::Vulkan);
    vk.api_support=Support::Unsupported;
    r=select_backend(p,&dx,&vk,&cpu);
    assert(r.valid()&&r.selected==Api::CpuReference&&r.status==SelectionStatus::SelectedFallback);
    p.allow_cpu_fallback=false;
    r=select_backend(p,&dx,&vk,&cpu);
    assert(!r.valid()&&r.status==SelectionStatus::PreferredUnavailable);
    p.preferred=Api::CpuReference;
    r=select_backend(p,&dx,&vk,&cpu);
    assert(r.valid()&&r.selected==Api::CpuReference&&r.status==SelectionStatus::SelectedPreferred);
    auto sw=make(Api::DirectX12,Support::Supported,true);
    p.preferred=Api::DirectX12;p.allow_cpu_fallback=true;
    r=select_backend(p,&sw,&vk,&cpu);
    assert(r.valid()&&r.selected==Api::CpuReference);
    p.allow_software_adapter=true;
    r=select_backend(p,&sw,&vk,&cpu);
    assert(r.valid()&&r.selected==Api::DirectX12);
    return 0;
}
