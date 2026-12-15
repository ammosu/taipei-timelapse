#include "scene.h"
#include <vulkan/vulkan.h>
#include <cstring>
#include <fstream>

#define VKOK(x) do{VkResult result_=(x);if(result_!=VK_SUCCESS)throw runtime_error(string(#x)+" Vulkan error "+to_string(result_));}while(0)
namespace {
struct Buffer{VkBuffer buf{};VkDeviceMemory mem{};void* ptr{};size_t size=0;};
struct Image{
 VkImage im{};VkImageView view{};VkDeviceMemory mem{};VkFormat fmt{};VkImageAspectFlags aspect{};VkExtent2D extent{};
 VkImageLayout layout=VK_IMAGE_LAYOUT_UNDEFINED;
};
struct Params {
 V eye;float fx;
 V right;float fy;
 V up;float haze;
 V forward;float year;
 V light;float range;
 V sx;float width;
 V sy;float height;
 V center;float cloud;
};
constexpr auto DS=VK_FORMAT_D32_SFLOAT,RGB=VK_FORMAT_R16G16B16A16_SFLOAT,OUT=VK_FORMAT_B8G8R8A8_UNORM;
constexpr auto READ=VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,COLOR=VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,DEPTH=VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
constexpr VkShaderStageFlags STAGES=VK_SHADER_STAGE_VERTEX_BIT|VK_SHADER_STAGE_FRAGMENT_BIT;
}
struct Renderer::Impl {
 VkInstance instance{};VkPhysicalDevice gpu{};VkDevice device{};VkQueue queue{};VkPhysicalDeviceMemoryProperties memory{};
 VkCommandPool pool{};VkCommandBuffer cmd{};VkFence fence{};
 VkDescriptorSetLayout layout{};VkPipelineLayout pl{};VkDescriptorPool dp{};VkDescriptorSet set{};
 VkPipeline world{},shadow{},post{},atlas{};VkSampler cmp{},linear{},nearest{};
 array<Buffer,Scene::slots> stable{};
 array<uint64_t,Scene::slots> uploaded{};
 vector<Scene::Span> draws;
 Buffer vertices{},pixels{};Image color{},depth{},shadows{},output{},plan{},topZ{};
 int width,height;
 VkDeviceMemory alloc(VkMemoryRequirements req,VkMemoryPropertyFlags flags,VkMemoryPropertyFlags prefer=0){
  VkMemoryAllocateInfo ci{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO}; ci.allocationSize=req.size;
  for(auto mask:{flags|prefer,flags})
  for(unsigned i=0;i<memory.memoryTypeCount;i++)if((req.memoryTypeBits&(1u<<i))&&(memory.memoryTypes[i].propertyFlags&mask)==mask){
   ci.memoryTypeIndex=i;VkDeviceMemory m;VKOK(vkAllocateMemory(device,&ci,nullptr,&m));return m;
  }throw runtime_error("No compatible Vulkan memory");
 }
 Buffer buffer(size_t size,VkBufferUsageFlags usage){
  Buffer b;b.size=size;VkBufferCreateInfo ci{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};ci.size=size;ci.usage=usage;VKOK(vkCreateBuffer(device,&ci,nullptr,&b.buf));
  VkMemoryRequirements req;vkGetBufferMemoryRequirements(device,b.buf,&req);// CPU reads back pixels frequently. Write-combined memory is prohibitively slow for it.
  b.mem=alloc(req,VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
   usage==VK_BUFFER_USAGE_TRANSFER_DST_BIT?VK_MEMORY_PROPERTY_HOST_CACHED_BIT:VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
  VKOK(vkBindBufferMemory(device,b.buf,b.mem,0));VKOK(vkMapMemory(device,b.mem,0,size,0,&b.ptr));return b;
 }
 void destroy(Buffer&b){if(b.buf){vkUnmapMemory(device,b.mem);vkDestroyBuffer(device,b.buf,nullptr);vkFreeMemory(device,b.mem,nullptr);b={};}}
 Image image(int w,int h,VkFormat fmt){
  Image i;i.fmt=fmt;i.extent={unsigned(w),unsigned(h)};i.aspect=fmt==DS?VK_IMAGE_ASPECT_DEPTH_BIT:VK_IMAGE_ASPECT_COLOR_BIT;
  VkImageCreateInfo ci{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};ci.imageType=VK_IMAGE_TYPE_2D;ci.format=fmt;ci.extent={unsigned(w),unsigned(h),1};ci.arrayLayers=ci.mipLevels=1;ci.samples=VK_SAMPLE_COUNT_1_BIT;
  ci.usage=(fmt==DS?VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT:VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT)|(fmt==OUT?VK_IMAGE_USAGE_TRANSFER_SRC_BIT:VK_IMAGE_USAGE_SAMPLED_BIT);
  VKOK(vkCreateImage(device,&ci,nullptr,&i.im));VkMemoryRequirements req;vkGetImageMemoryRequirements(device,i.im,&req);i.mem=alloc(req,VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
  VKOK(vkBindImageMemory(device,i.im,i.mem,0));VkImageViewCreateInfo vi{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};vi.image=i.im;vi.viewType=VK_IMAGE_VIEW_TYPE_2D;vi.format=fmt;vi.subresourceRange={i.aspect,0,1,0,1};
  VKOK(vkCreateImageView(device,&vi,nullptr,&i.view));return i;
 }
 VkSampler sampler(bool comp,bool lin){
  VkSamplerCreateInfo ci{VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};ci.magFilter=ci.minFilter=lin?VK_FILTER_LINEAR:VK_FILTER_NEAREST;
  ci.addressModeU=ci.addressModeV=ci.addressModeW=VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;ci.compareEnable=comp;ci.compareOp=VK_COMPARE_OP_LESS_OR_EQUAL;
  VkSampler s;VKOK(vkCreateSampler(device,&ci,nullptr,&s));return s;
 }
 VkShaderModule load(string name){
  auto path=fs::canonical("/proc/self/exe").parent_path()/(name+".spv");
  ifstream in(path,ios::binary|ios::ate);if(!in)throw runtime_error("Cannot open "+path.string());
  vector<uint32_t> data(size_t(in.tellg())/4);in.seekg(0);in.read((char*)data.data(),data.size()*4);
  VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=data.size()*4;ci.pCode=data.data();VkShaderModule m;
  VKOK(vkCreateShaderModule(device,&ci,nullptr,&m));return m;
 }
 VkPipeline pipeline(string name,VkFormat fmt,bool z){
  bool shade=name=="shadow",full=name=="post";
  VkPipelineShaderStageCreateInfo stages[2]{};
  for(int j=0;j<2;j++){auto&s=stages[j];s.sType=VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;s.stage=j?VK_SHADER_STAGE_FRAGMENT_BIT:VK_SHADER_STAGE_VERTEX_BIT;s.module=load(name+(j?".frag":".vert"));s.pName="main";}
  VkVertexInputBindingDescription bind{0,sizeof(Vert),VK_VERTEX_INPUT_RATE_VERTEX};
  VkVertexInputAttributeDescription at[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,0},{1,0,VK_FORMAT_R32_UINT,12},{2,0,VK_FORMAT_R32G32B32_SFLOAT,16},{3,0,VK_FORMAT_R32G32_SFLOAT,28}};
  VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
  if(!full){vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&bind;vi.vertexAttributeDescriptionCount=name=="map"?2:4;vi.pVertexAttributeDescriptions=at;}
  VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
  VkPipelineViewportStateCreateInfo vs{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vs.viewportCount=vs.scissorCount=1;
  VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.lineWidth=1;rs.depthBiasEnable=shade;rs.depthBiasConstantFactor=1.5f;rs.depthBiasSlopeFactor=1.6f;
  VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
  VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=ds.depthWriteEnable=z;ds.depthCompareOp=shade?VK_COMPARE_OP_LESS:VK_COMPARE_OP_GREATER;
  VkPipelineColorBlendAttachmentState ba{};ba.colorWriteMask=15;
  VkPipelineColorBlendStateCreateInfo bs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};bs.attachmentCount=shade?0:1;bs.pAttachments=&ba;
  VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};
  VkPipelineDynamicStateCreateInfo dyns{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dyns.dynamicStateCount=2;dyns.pDynamicStates=dyn;
  VkPipelineRenderingCreateInfo ri{VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};ri.colorAttachmentCount=shade?0:1;ri.pColorAttachmentFormats=&fmt;ri.depthAttachmentFormat=z?DS:VK_FORMAT_UNDEFINED;
  VkGraphicsPipelineCreateInfo ci{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};ci.pNext=&ri;ci.stageCount=2;ci.pStages=stages;ci.pVertexInputState=&vi;ci.pInputAssemblyState=&ia;ci.pViewportState=&vs;ci.pRasterizationState=&rs;ci.pMultisampleState=&ms;ci.pDepthStencilState=&ds;ci.pColorBlendState=&bs;ci.pDynamicState=&dyns;ci.layout=pl;
  VkPipeline p;VKOK(vkCreateGraphicsPipelines(device,VK_NULL_HANDLE,1,&ci,nullptr,&p));for(auto&s:stages)if(s.module)vkDestroyShaderModule(device,s.module,nullptr);return p;
 }
 Impl(int w,int h):width(w),height(h){
  VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};app.apiVersion=VK_API_VERSION_1_3;app.pApplicationName="Taipei";
  VkInstanceCreateInfo ic{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};ic.pApplicationInfo=&app;
  VKOK(vkCreateInstance(&ic,nullptr,&instance));uint32_t n=0;VKOK(vkEnumeratePhysicalDevices(instance,&n,nullptr));
  if(!n)throw runtime_error("Vulkan 1.3 device required");
  vector<VkPhysicalDevice> gpus(n);VKOK(vkEnumeratePhysicalDevices(instance,&n,gpus.data()));gpu=gpus[0];VkPhysicalDeviceProperties prop;
  for(auto g:gpus){vkGetPhysicalDeviceProperties(g,&prop);if(prop.deviceType==VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU){gpu=g;break;}}
  vkGetPhysicalDeviceProperties(gpu,&prop);fprintf(stderr,"%s  %d x %d\n",prop.deviceName,w,h);
  vkGetPhysicalDeviceMemoryProperties(gpu,&memory);vkGetPhysicalDeviceQueueFamilyProperties(gpu,&n,nullptr);vector<VkQueueFamilyProperties> qs(n);vkGetPhysicalDeviceQueueFamilyProperties(gpu,&n,qs.data());
  uint32_t q=0;while(q<n&&!(qs[q].queueFlags&VK_QUEUE_GRAPHICS_BIT))q++;
  VkDeviceQueueCreateInfo qi{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};float pri=.45;qi.queueFamilyIndex=q;qi.queueCount=1;qi.pQueuePriorities=&pri;
  VkPhysicalDeviceDynamicRenderingFeatures dr{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES};dr.dynamicRendering=true;
  VkDeviceCreateInfo dc{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};dc.pNext=&dr;dc.queueCreateInfoCount=1;dc.pQueueCreateInfos=&qi;VKOK(vkCreateDevice(gpu,&dc,nullptr,&device));vkGetDeviceQueue(device,q,0,&queue);
  VkCommandPoolCreateInfo cp{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};cp.queueFamilyIndex=q;cp.flags=VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;VKOK(vkCreateCommandPool(device,&cp,nullptr,&pool));
  VkCommandBufferAllocateInfo ca{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};ca.commandPool=pool;ca.commandBufferCount=1;VKOK(vkAllocateCommandBuffers(device,&ca,&cmd));
  VkFenceCreateInfo fc{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};VKOK(vkCreateFence(device,&fc,nullptr,&fence));
  color=image(w,h,RGB);depth=image(w,h,DS);output=image(w,h,OUT);shadows=image(4096,4096,DS);pixels=buffer(size_t(w)*h*4,VK_BUFFER_USAGE_TRANSFER_DST_BIT);
  plan=image(1536,1536,RGB);topZ=image(1536,1536,DS);
  cmp=sampler(true,true);linear=sampler(false,true);nearest=sampler(false,false);
  VkDescriptorSetLayoutBinding b[4];for(unsigned i=0;i<4;i++)b[i]={i,VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,1,VK_SHADER_STAGE_FRAGMENT_BIT,nullptr};
  VkDescriptorSetLayoutCreateInfo dl{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dl.bindingCount=4;dl.pBindings=b;VKOK(vkCreateDescriptorSetLayout(device,&dl,nullptr,&layout));
  VkPushConstantRange pr{STAGES,0,sizeof(Params)};VkPipelineLayoutCreateInfo lc{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};lc.setLayoutCount=1;lc.pSetLayouts=&layout;lc.pushConstantRangeCount=1;lc.pPushConstantRanges=&pr;VKOK(vkCreatePipelineLayout(device,&lc,nullptr,&pl));
  VkDescriptorPoolSize ps{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,4};VkDescriptorPoolCreateInfo pc{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};pc.maxSets=1;pc.poolSizeCount=1;pc.pPoolSizes=&ps;VKOK(vkCreateDescriptorPool(device,&pc,nullptr,&dp));
  VkDescriptorSetAllocateInfo da{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};da.descriptorPool=dp;da.descriptorSetCount=1;da.pSetLayouts=&layout;VKOK(vkAllocateDescriptorSets(device,&da,&set));
  VkDescriptorImageInfo ii[]={{cmp,shadows.view,READ},{linear,color.view,READ},{nearest,depth.view,READ},{linear,plan.view,READ}};
  VkWriteDescriptorSet wr{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};wr.dstSet=set;wr.descriptorCount=4;wr.descriptorType=ps.type;wr.pImageInfo=ii;vkUpdateDescriptorSets(device,1,&wr,0,nullptr);
  atlas=pipeline("map",RGB,true);shadow=pipeline("shadow",DS,true);world=pipeline("world",RGB,true);post=pipeline("post",OUT,false);
 }
 void transition(Image&i,VkImageLayout to){
  VkImageMemoryBarrier b{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};b.oldLayout=i.layout;b.newLayout=to;b.srcQueueFamilyIndex=b.dstQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED;b.image=i.im;b.subresourceRange={i.aspect,0,1,0,1};
  b.srcAccessMask=i.layout==VK_IMAGE_LAYOUT_UNDEFINED?0:VK_ACCESS_MEMORY_WRITE_BIT;b.dstAccessMask=VK_ACCESS_MEMORY_READ_BIT|VK_ACCESS_MEMORY_WRITE_BIT;
  vkCmdPipelineBarrier(cmd,VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,0,0,nullptr,0,nullptr,1,&b);i.layout=to;
 }
 void pass(VkPipeline pipe,Image* c,Image* z,uint32_t count){
  auto e=(c?c:z)->extent;
  VkRenderingAttachmentInfo ac{VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};ac.loadOp=VK_ATTACHMENT_LOAD_OP_CLEAR;ac.storeOp=VK_ATTACHMENT_STORE_OP_STORE;
  auto az=ac;
  VkRenderingInfo ri{VK_STRUCTURE_TYPE_RENDERING_INFO};ri.renderArea.extent=e;ri.layerCount=1;
  if(c){transition(*c,COLOR);ac.imageView=c->view;ac.imageLayout=COLOR;ri.colorAttachmentCount=1;ri.pColorAttachments=&ac;}
  if(z){transition(*z,DEPTH);az.imageView=z->view;az.imageLayout=DEPTH;az.clearValue.depthStencil.depth=c?0:1;ri.pDepthAttachment=&az;}
  vkCmdBeginRendering(cmd,&ri);vkCmdBindPipeline(cmd,VK_PIPELINE_BIND_POINT_GRAPHICS,pipe);
  VkViewport vp{0,0,float(e.width),float(e.height),0,1};vkCmdSetViewport(cmd,0,1,&vp);vkCmdSetScissor(cmd,0,1,&ri.renderArea);
  if(pipe==post)vkCmdDraw(cmd,count,1,0,0);
  else for(auto batch:draws){
   auto& buffer=batch.slot<0?vertices:stable[batch.slot];
   VkDeviceSize offset=0;
   vkCmdBindVertexBuffers(cmd,0,1,&buffer.buf,&offset);
   vkCmdDraw(cmd,batch.count,1,batch.first,0);
  }
  vkCmdEndRendering(cmd);
 }
 Frame draw(const Scene&s,Camera cam,bool update){
  size_t size=s.v.size()*sizeof(Vert);if(size>vertices.size){destroy(vertices);vertices=buffer(size+32*1024*1024,VK_BUFFER_USAGE_VERTEX_BUFFER_BIT);update=true;}
  if(update){
   draws=s.draws;
   if(size)memcpy(vertices.ptr,s.v.data(),size);
   for(auto batch:draws){
    int i=batch.slot;
    if(i<0)continue;
    auto& part=s.packages[i];
    if(uploaded[i]==part.revision)continue;
    size_t bytes=part.mesh.size()*sizeof(Vert);
    if(bytes>stable[i].size){
     destroy(stable[i]);
     stable[i]=buffer(bytes+bytes/4+262144,VK_BUFFER_USAGE_VERTEX_BUFFER_BIT);
    }
    memcpy(stable[i].ptr,part.mesh.data(),bytes);
    uploaded[i]=part.revision;
   }
  }
  VKOK(vkResetCommandBuffer(cmd,0));VkCommandBufferBeginInfo cb{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};cb.flags=VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;VKOK(vkBeginCommandBuffer(cmd,&cb));
  V light=unit(s.sun),sx=unit(cross(Z,light)),f=cam.forward(),r=cam.right();float fy=tanf(cam.fov*rad*.5f);
  Params p{cam.p,fy*width/height,r,fy,cross(r,f),cam.p.z>90?.000292f:.000661f,f,float(s.year),light,s.shadowRange,sx,float(width),cross(light,sx),float(height),{0,0,12},s.cloud};
  vkCmdPushConstants(cmd,pl,STAGES,0,sizeof p,&p);vkCmdBindDescriptorSets(cmd,VK_PIPELINE_BIND_POINT_GRAPHICS,pl,0,1,&set,0,nullptr);

  if(update){pass(atlas,&plan,&topZ,s.v.size());transition(plan,READ);pass(shadow,nullptr,&shadows,s.v.size());transition(shadows,READ);}
  pass(world,&color,&depth,s.v.size());transition(color,READ);transition(depth,READ);
  pass(post,&output,nullptr,3);transition(output,VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
  VkBufferImageCopy copy{};copy.imageSubresource={VK_IMAGE_ASPECT_COLOR_BIT,0,0,1};copy.imageExtent={unsigned(width),unsigned(height),1};
  vkCmdCopyImageToBuffer(cmd,output.im,output.layout,pixels.buf,1,&copy);
  VKOK(vkEndCommandBuffer(cmd));VkSubmitInfo si{VK_STRUCTURE_TYPE_SUBMIT_INFO};si.commandBufferCount=1;si.pCommandBuffers=&cmd;
  VKOK(vkQueueSubmit(queue,1,&si,fence));VKOK(vkWaitForFences(device,1,&fence,true,UINT64_MAX));VKOK(vkResetFences(device,1,&fence));
  return {width,height,(unsigned char*)pixels.ptr};
 }
 ~Impl(){
  vkDeviceWaitIdle(device);destroy(vertices);destroy(pixels);for(auto& b:stable)destroy(b);
  for(auto i:{color,depth,shadows,output,plan,topZ}){vkDestroyImageView(device,i.view,nullptr);vkDestroyImage(device,i.im,nullptr);vkFreeMemory(device,i.mem,nullptr);}
  for(auto p:{world,shadow,post,atlas})vkDestroyPipeline(device,p,nullptr);
  for(auto s:{nearest,linear,cmp})vkDestroySampler(device,s,nullptr);
  vkDestroyDescriptorPool(device,dp,nullptr);vkDestroyPipelineLayout(device,pl,nullptr);vkDestroyDescriptorSetLayout(device,layout,nullptr);vkDestroyFence(device,fence,nullptr);vkDestroyCommandPool(device,pool,nullptr);vkDestroyDevice(device,nullptr);vkDestroyInstance(instance,nullptr);
 }
};
Renderer::Renderer(int w,int h):o(new Impl(w,h)){}
Renderer::~Renderer(){delete o;}
Frame Renderer::draw(const Scene&s,Camera c,bool u){return o->draw(s,c,u);}
