#include <rex/perf/path_profile.h>
#include <rex/x360/render_hooks.h>
#include "ac1_command_processor.h"
#include "translator/ac1_translator.h"

#include <rex/graphics/registers.h>
#include <rex/graphics/register_file.h>
#include <cstdio>

#include <rex/graphics/graphics_system.h>
#include <rex/ui/deko3d/presentador.h>
#include <rex/x360/decodificador.h>

namespace ac1::gpu {

Ac1CommandProcessor::Ac1CommandProcessor(
    rex::graphics::GraphicsSystem* graphics,
    rex::system::KernelState* kernel)
    : CommandProcessor(graphics, kernel) {
}

Ac1CommandProcessor::~Ac1CommandProcessor() = default;

bool Ac1CommandProcessor::SetupContext() {
    auto* provider =
        static_cast<rex::deko3d::ProveedorDeko3d*>(
            graphics_system_->provider());

    if (!provider || !memory_) {
        return false;
    }

    renderer_ = std::make_unique<rex::x360::RenderDk>(
        *provider, memory_);

    return true;
}

void Ac1CommandProcessor::ShutdownContext() {
    renderer_.reset();
}

rex::graphics::Shader* Ac1CommandProcessor::LoadShader(
    rex::graphics::xenos::ShaderType shader_type,
    uint32_t guest_address,
    const uint32_t* host_address,
    uint32_t dword_count) {

    if (!host_address || !dword_count) {
        return nullptr;
    }

    ShaderKey key{
        static_cast<uint32_t>(shader_type),
        std::vector<uint32_t>(
            host_address, host_address + dword_count)
    };

    auto it = shader_cache_.find(key);

    if (it != shader_cache_.end()) {
        return it->second.get();
    }

    uint64_t hash = 14695981039346656037ULL;

    for (uint32_t word : key.second) {
        hash ^= word;
        hash *= 1099511628211ULL;
    }

    auto shader = std::make_unique<rex::graphics::Shader>(
        shader_type, hash, host_address, dword_count);

    auto* result = shader.get();

    shader_cache_.emplace(
        std::move(key), std::move(shader));

    return result;
}


const rex::x360::EntradaShader*
Ac1CommandProcessor::GetTranslatedShader(
    const rex::graphics::Shader* shader,
    bool vertex,
    uint32_t interpolators,
    uint32_t pixel_position
) {
    if (!shader)
        return nullptr;

    TranslationKey key{
        shader,
        vertex,
        interpolators,
        pixel_position
    };

    auto it = translation_cache_.find(key);

    if (it != translation_cache_.end())
        return it->second.get();

    auto entry =
        std::make_unique<rex::x360::EntradaShader>();

    std::string error;

    if (!TranslateShader(
            vertex,
            shader->ucode_data(),
            interpolators,
            pixel_position,
            *entry,
            error)) {

        std::fprintf(stderr,
            "[AC1] Shader translation failed: %s\\n",
            error.c_str());

        translation_cache_.emplace(key, nullptr);
        return nullptr;
    }

    entry->numero = ++shader_number_;

    if (vertex) {
        std::fprintf(stderr,
            "[AC1-VS] id=%u words=%zu elements=%zu\n",
            entry->numero,
            entry->microcodigo.size(),
            entry->elementos.size());
    }


    auto* result = entry.get();

    translation_cache_.emplace(
        key, std::move(entry)
    );

    return result;
}

void Ac1CommandProcessor::WriteRegister(
    uint32_t index, uint32_t value) {

    const uint32_t offset = index - 0x4000u;

    if (offset < 0x800u && register_file_) {
        if (register_file_->values[index] != value) {
            const uint32_t stage = offset >> 10;
            const uint32_t slot = (offset & 0x3FFu) >> 2;
            uint32_t* dirty = dirty_constants_ + stage * 2;

            if (slot < dirty[0])
                dirty[0] = slot;

            if (slot + 1 > dirty[1])
                dirty[1] = slot + 1;

            if (stage == 0)
                ++constants_generation_vs_;
            else
                ++constants_generation_ps_;
        }
    }

    rex::graphics::CommandProcessor::WriteRegister(index, value);
}

bool Ac1CommandProcessor::IssueDraw(
    rex::graphics::xenos::PrimitiveType prim_type,
    uint32_t index_count,
    IndexBufferInfo* index_buffer_info,
    bool major_mode_explicit) {
  REX_PATH(rex_path::Scope prep{rex_path::Prepare};)
    if (!renderer_ || !register_file_) {
        return false;
    }

    if (rex::x360::EsCopia(register_file_->values)) {
        return IssueCopy();
    }

    if (!renderer_ || !register_file_)
        return false;

    using namespace rex::graphics;

    const auto program =
        register_file_->Get<reg::SQ_PROGRAM_CNTL>();

    const auto context =
        register_file_->Get<reg::SQ_CONTEXT_MISC>();

    const uint32_t interpolators =
        program.vs_export_count + 1;

    const uint32_t pixel_position =
        program.param_gen && context.param_gen_pos < 16
        ? context.param_gen_pos : 0xFFu;

    const bool depth_only =
        (register_file_->values[
            XE_GPU_REG_RB_MODECONTROL] & 7) == 5;

    auto* vs = GetTranslatedShader(
        active_vertex_shader(),
        true,
        interpolators,
        0xFFu
    );

    auto* ps = depth_only ? nullptr :
        GetTranslatedShader(
            active_pixel_shader(),
            false,
            interpolators,
            pixel_position
        );

    if (!vs || (!ps && !depth_only))
        return false;

    const uint64_t generation = ++draw_generation_;

    rex::x360::PeticionDibujo request;

    request.registros = register_file_->values;
    request.vs = vs;
    request.ps = ps;

    request.vs_microcodigo =
        active_vertex_shader()->ucode_data();

    request.generacion_vs = generation;
    request.generacion_constantes_vs = constants_generation_vs_;
    request.generacion_constantes_ps = constants_generation_ps_;
    request.sucio_constantes = dirty_constants_;
    request.generacion_fetch = generation;
    request.generacion_encuadre = generation;

    REX_PATH(rex_path::draws.add(); rex_path::Scope recording{rex_path::Draw};)
    return renderer_->Dibujar(request);
}

bool Ac1CommandProcessor::IssueCopy() {
    REX_PATH(rex_path::Scope copying{rex_path::Copy};)
    if (!renderer_ || !register_file_) {
        return false;
    }

    auto registers =
        rex::x360::LeerRegistrosCopia(
            register_file_->values);

    return renderer_->Copiar(registers);
}

void Ac1CommandProcessor::IssueSwap(
    uint32_t frontbuffer_ptr,
    uint32_t frontbuffer_width,
    uint32_t frontbuffer_height) {
    REX_PATH(rex_path::swaps.add(); rex_path::Scope swapping{rex_path::Swap};)
    if (!renderer_ || !register_file_)
        return;

    auto* presenter = graphics_system_->presenter();

    if (!presenter)
        return;

    const auto swap =
        rex::x360::LeerTexturaSwap(register_file_->values);

    static uint64_t previous_generation = 0;
    static uint32_t gameplay_streak = 0;
    static bool captured = false;

    const uint64_t draws =
        draw_generation_ - previous_generation;

    previous_generation = draw_generation_;

    if (!captured) {
        if (draws >= 1000) {
            ++gameplay_streak;

            if (gameplay_streak % 10 == 0) {
                fprintf(stderr,
                    "[AC1-CAPTURE] heavy frames: %u\n",
                    gameplay_streak);
                fflush(stderr);
            }
        }

        if (gameplay_streak >= 30) {
            captured = true;

            rex::x360::g_volcar_dibujos_captura.store(
                2, std::memory_order_relaxed);

            fprintf(stderr,
                "[AC1-CAPTURE] gameplay requested: %llu draws\n",
                static_cast<unsigned long long>(draws));

            fflush(stderr);
        }
    }

    renderer_->Presentar(
        presenter,
        swap,
        frontbuffer_width,
        frontbuffer_height
    );
}

}
