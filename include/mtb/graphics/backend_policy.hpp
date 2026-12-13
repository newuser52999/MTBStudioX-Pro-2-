#pragma once
#include "adapter_capabilities.hpp"

namespace mtb { namespace graphics {

struct BackendPolicy {
    Api preferred = Api::DirectX12;
    bool allow_cpu_fallback = true;
    bool allow_software_adapter = false;
};

enum class SelectionStatus : std::uint8_t {
    SelectedPreferred,
    SelectedFallback,
    PreferredUnavailable,
    NoUsableBackend,
    InvalidPolicy
};

struct BackendSelection {
    Api selected = Api::CpuReference;
    SelectionStatus status = SelectionStatus::NoUsableBackend;
    bool valid() const noexcept {
        return status == SelectionStatus::SelectedPreferred ||
               status == SelectionStatus::SelectedFallback;
    }
};

inline BackendSelection select_backend(
    const BackendPolicy& policy,
    const AdapterCapabilities* dx12,
    const AdapterCapabilities* vulkan,
    const AdapterCapabilities* cpu) noexcept {

    if (policy.preferred != Api::DirectX12 &&
        policy.preferred != Api::Vulkan &&
        policy.preferred != Api::CpuReference) {
        return {Api::CpuReference, SelectionStatus::InvalidPolicy};
    }

    const AdapterCapabilities* preferred = nullptr;
    if (policy.preferred == Api::DirectX12) preferred = dx12;
    else if (policy.preferred == Api::Vulkan) preferred = vulkan;
    else preferred = cpu;

    if (preferred && preferred->api_support == Support::Supported &&
        (preferred->api == Api::CpuReference ||
         policy.allow_software_adapter || !preferred->software_adapter)) {
        return {policy.preferred, SelectionStatus::SelectedPreferred};
    }

    if (policy.preferred == Api::CpuReference || !policy.allow_cpu_fallback) {
        return {Api::CpuReference, SelectionStatus::PreferredUnavailable};
    }

    if (cpu && cpu->available()) {
        return {Api::CpuReference, SelectionStatus::SelectedFallback};
    }

    return {Api::CpuReference, SelectionStatus::NoUsableBackend};
}

}} // namespace mtb::graphics
