#include "GraphBuilder.hpp"

#include "Nodes.hpp"
#include "triglav/Hashing.hpp"

#include <ranges>

namespace triglav::render_core {

using namespace name_literals;

ComputePassBuilder::ComputePassBuilder(const GraphNodeName node_name, GraphBuilder& graph_builder) :
    m_node_name(node_name),
    m_graph_builder(graph_builder)
{
}

ComputePassBuilder::~ComputePassBuilder()
{
   [[maybe_unused]] const bool res = m_graph_builder.m_container.insert_node<ComputePassNode>(m_node_name, {std::move(m_pending_pass)});
   assert(res && "Out of memory");
}

void ComputePassBuilder::bind_shader(const ComputeShaderName shader)
{
   m_pending_pass.shader = shader;
}

void ComputePassBuilder::bind_constant_buffer(Name property, Name buffer)
{
   m_pending_pass.default_block().dynamic.bindings.emplace_back(property, buffer, ShaderBindingType::ConstantBuffer);
}

void ComputePassBuilder::bind_structured_buffer(Name property, Name buffer)
{
   m_pending_pass.default_block().dynamic.bindings.emplace_back(property, buffer, ShaderBindingType::StructuredBuffer);
}

void ComputePassBuilder::dispatch(const Vector3i& dims)
{
   m_pending_pass.dispatch_dims = dims;
}

GraphBuilder::GraphBuilder()
{
   m_container.insert_node<ExternalNode>("external"_name, {});
}

void GraphBuilder::import_texture(const GraphResourceName name, const Texture texture)
{
   m_external_textures[name] = texture;
   m_external_mutations[name] = name;
   this->add_produced_resource("external"_name, name);
}

void GraphBuilder::import_buffer(const GraphResourceName name, const Buffer buffer)
{
   m_external_buffers[name] = buffer;
   m_external_mutations[name] = name;
   this->add_produced_resource("external"_name, name);
}

void GraphBuilder::declare_buffer(const GraphResourceName name, const mem_size buffer_size)
{
   m_transient_buffers[name] = BufferCreateInfo{
      .buffer_size = buffer_size,
      .usage = BufferUsage::None,
   };
}

void GraphBuilder::copy_buffer(const Name node_name, const Name source_buffer, const Name dest_buffer)
{
   assert(m_container.node(node_name) == nullptr);
   this->add_consumed_resource(node_name, source_buffer);
   this->add_produced_resource(node_name, dest_buffer);

   [[maybe_unused]] const bool res = m_container.insert_node<CopyBufferNode>(node_name, {source_buffer, dest_buffer});
   assert(res && "Out of memory");
}

ComputePassBuilder GraphBuilder::compute_pass(const Name node_name)
{
   return {node_name, *this};
}

void GraphBuilder::finalize()
{
   for (const auto consumer : m_container.all_nodes() | std::views::keys) {
      auto [from, to] = m_consumer_map.equal_range(consumer);
      for (auto it = from; it != to; ++it) {
         auto producer = m_resource_producer_map[it->second];
         m_container.add_dependency(consumer, producer);
      }
   }
}

void GraphBuilder::add_consumed_resource(const GraphNodeName target, const GraphResourceName consumed)
{
   m_consumer_map.insert({target, this->consume(consumed)});
}

void GraphBuilder::add_produced_resource(const GraphNodeName target, GraphResourceName produced)
{
   produced = this->mutate(produced);
   assert(!m_resource_producer_map.contains(produced));
   m_resource_producer_map.insert({produced, target});
}

GraphResourceName GraphBuilder::mutate(const GraphResourceName resource)
{
   auto it = m_external_mutations.find(resource);
   if (it == m_external_mutations.end())
      return resource;

   it->second = next_hash(it->second);
   return it->second;
}

GraphResourceName GraphBuilder::consume(const GraphResourceName resource)
{
   auto it = m_external_mutations.find(resource);
   if (it == m_external_mutations.end())
      return resource;

   return it->second;
}

}// namespace triglav::render_core
