#pragma once

#include <memory>
#include <map>
#include <tuple>
#include <vector>
#include <rex/graphics/pipeline/shader/shader.h>
#include <rex/graphics/command_processor.h>

#include <rex/x360/deko/render.h>

namespace ac1::gpu {

class Ac1CommandProcessor final
    : public rex::graphics::CommandProcessor {
public:
    Ac1CommandProcessor(
        rex::graphics::GraphicsSystem* graphics,
        rex::system::KernelState* kernel);

    ~Ac1CommandProcessor() override;

    void WriteRegister(uint32_t index, uint32_t value) override;

    void IssueSwap(uint32_t frontbuffer_ptr,
                   uint32_t frontbuffer_width,
                   uint32_t frontbuffer_height) override;

protected:
    bool SetupContext() override;
    void ShutdownContext() override;

    rex::graphics::Shader* LoadShader(
        rex::graphics::xenos::ShaderType shader_type,
        uint32_t guest_address,
        const uint32_t* host_address,
        uint32_t dword_count) override;

    bool IssueDraw(
        rex::graphics::xenos::PrimitiveType prim_type,
        uint32_t index_count,
        IndexBufferInfo* index_buffer_info,
        bool major_mode_explicit) override;

    bool IssueCopy() override;

private:
    using TranslationKey = std::tuple<
        const rex::graphics::Shader*,
        bool,
        uint32_t,
        uint32_t
    >;

    std::map<
        TranslationKey,
        std::unique_ptr<rex::x360::EntradaShader>
    > translation_cache_;

    const rex::x360::EntradaShader* GetTranslatedShader(
        const rex::graphics::Shader* shader,
        bool vertex,
        uint32_t interpolators,
        uint32_t pixel_position
    );

    uint64_t draw_generation_ = 0;

    uint64_t constants_generation_vs_ = 1;
    uint64_t constants_generation_ps_ = 1;

    uint32_t dirty_constants_[4] = {
        0, 256,
        0, 256
    };
    uint32_t shader_number_ = 0;

    using ShaderKey = std::pair<uint32_t, std::vector<uint32_t>>;
    std::map<ShaderKey, std::unique_ptr<rex::graphics::Shader>> shader_cache_;

    std::unique_ptr<rex::x360::RenderDk> renderer_;
};

}
