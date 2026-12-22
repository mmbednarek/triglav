#pragma once

#include "ComputePass.hpp"
#include "GraphContainer.hpp"

#include "triglav/Name.hpp"

namespace triglav::render_core {

class GraphBuilder;

class ComputePassBuilder
{
 public:
   ComputePassBuilder(GraphNodeName node_name, GraphBuilder& graph_builder);
   ~ComputePassBuilder();

   TG_DELETE_ALL(ComputePassBuilder)

   void bind_shader(ComputeShaderName shader);
   void bind_constant_buffer(Name property, Name buffer);
   void bind_structured_buffer(Name property, Name buffer);
   void dispatch(const Vector3i& dims);

 private:
   GraphNodeName m_node_name;
   GraphBuilder& m_graph_builder;
   ComputePass m_pending_pass;
};

class GraphBuilder
{
   friend ComputePassBuilder;

 public:
   GraphBuilder();

   void import_texture(GraphResourceName name, Texture texture);
   void import_buffer(GraphResourceName name, Buffer buffer);

   void declare_buffer(GraphResourceName name, mem_size buffer_size);

   void copy_buffer(GraphNodeName node_name, GraphResourceName source_buffer, GraphResourceName dest_buffer);
   ComputePassBuilder compute_pass(GraphNodeName node_name);

   void finalize();

 private:
   void add_consumed_resource(GraphNodeName target, GraphResourceName consumed);
   void add_produced_resource(GraphNodeName target, GraphResourceName produced);

   GraphResourceName mutate(GraphResourceName resource);
   GraphResourceName consume(GraphResourceName resource);

   GraphContainer m_container;

   std::map<GraphResourceName, GraphNodeName> m_resource_producer_map;
   std::multimap<GraphNodeName, GraphResourceName> m_consumer_map;

   std::map<GraphResourceName, GraphResourceName> m_external_mutations;

   std::map<GraphResourceName, Texture> m_external_textures;
   std::map<GraphResourceName, Buffer> m_external_buffers;

   std::map<GraphResourceName, TextureCreateInfo> m_transient_textures;
   std::map<GraphResourceName, BufferCreateInfo> m_transient_buffers;
};

}// namespace triglav::render_core

#define TG_COMPUTE_PASS(node_name, graph, pass_builder) \
   if (::triglav::render_core::ComputePassBuilder pass_builder = (graph).compute_pass(node_name); true)
