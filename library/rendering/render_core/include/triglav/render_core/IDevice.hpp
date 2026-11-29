#pragma once

#include "CommandList.hpp"
#include "RenderCore.hpp"

#include <span>

namespace triglav::render_core {

class IDevice
{
 public:
   virtual ~IDevice() = default;

   [[nodiscard]] virtual Status create_textures(std::span<const TextureCreateInfo> create_infos, std::span<Texture> out_textures) const = 0;
   [[nodiscard]] virtual Status create_buffers(std::span<const BufferCreateInfo> create_infos, std::span<Buffer> out_buffers) const = 0;
   [[nodiscard]] virtual Result<Job> compile_job(const CommandList& list) = 0;
};

}// namespace triglav::render_core