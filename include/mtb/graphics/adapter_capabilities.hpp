#pragma once
#include <cstdint>

namespace mtb { namespace graphics {

enum class Api : std::uint8_t { CpuReference, DirectX12, Vulkan };
enum class Support : std::uint8_t { Unknown, Unsupported, Supported };

struct AdapterCapabilities {
    std::uint32_t vendor_id = 0;
    std::uint32_t device_id = 0;
    std::uint64_t dedicated_video_memory_bytes = 0;
    std::uint32_t api_feature_level = 0;
    Api api = Api::CpuReference;
    Support api_support = Support::Unknown;
    Support shader_model_support = Support::Unknown;
    Support ray_tracing_support = Support::Unknown;
    bool software_adapter = false;

    bool valid() const noexcept {
        if (api == Api::CpuReference) return api_support == Support::Supported;
        return vendor_id != 0 && api_support != Support::Unknown;
    }

    bool available() const noexcept {
        return api == Api::CpuReference
            ? api_support == Support::Supported
            : !software_adapter && api_support == Support::Supported;
    }

    bool supports_shaders() const noexcept {
        return available() && shader_model_support == Support::Supported;
    }

    bool supports_ray_tracing() const noexcept {
        return available() && ray_tracing_support == Support::Supported;
    }
};

inline bool supports_api(const AdapterCapabilities& caps, Api requested) noexcept {
    return caps.api == requested && caps.available();
}

}} // namespace mtb::graphics
