#pragma once

#include <d3d12.h>
#include "../Engine/IRenderer.h"

class Mesh;
class Fence;
struct Light;
class Camera;
class Factory;
struct Texture;
class SwapChain;
class Transform;
class Descriptors;
class ImageLoader;
class RenderDevice;
class RenderTarget;
struct ID3D12Resource;
class CommandContext;
class PipelineStateObject;
class ParticleSystemResource;
struct ID3D12CommandQueue;

struct D3D12_CPU_DESCRIPTOR_HANDLE;
struct D3D12_GPU_DESCRIPTOR_HANDLE;
template<typename T>
class ConstantBuffer;

#include "Cbuffers.h"

class RenderEngine : public IRenderer
{
public:
	RenderEngine() = default;
	virtual ~RenderEngine();

	bool Init(int _width, int _height, void* _nativeHandle) override;
	void BeginDraw() override;
	void DrawShadow(Mesh* _mesh, Matrix _matrix) override;
	void Draw(Mesh* _mesh, Texture* _texture, Matrix _matrix) override;
	void CloseDraw() override;
	void BeginDrawUI() override;
	void DrawUI(Texture* _texture, Vector2f _position, Vector2f _size, Vector4f _color, Vector4f _uvRect = { 0.0f, 0.0f, 1.0f, 1.0f }) override;
	bool Resize(int _width, int _height) override;
	Vector3f ScreenToWorld(const Vector2i& _position) override;
	void InitMesh(Mesh& _mesh, Geometry _geo) override;
	void Update(float _dt) override;

	IParticleSystemResource* CreateParticleSystem(uint32_t _maxParticles) override;
	void UpdateParticles(IParticleSystemResource* _resource, const ParticleUpdateParams& _params) override;
	void DrawParticles(IParticleSystemResource* _resource, Texture* _texture) override;

	IPostProcessSystemRessource* CreatePostProcessSystem() override;
	void DrawPostProcess(IPostProcessSystemRessource* _resource, const PostProcessParams& _params, WString _shaderPath) override;

	float GCAspectRatio() const override;
	Texture* LoadTexture(const WString _path) override;
	Camera* GCamera() const override { return m_camera; }
	Transform* GCameraTransform() const override { return m_cameraTransform; }
	void SCameraTransform(Transform* _component) override;
	void SCamera(Camera* _camera) override;
	void SLight(Light* _light, int _type) override;
	void AddLight(Light* _light, int _type) override;
	bool m4xMsaaState = 0;
	uint32 m4xMsaaQuality = 0;

	Matrix BuildViewMatrix() const override;
	Matrix BuildProjMatrix() const override;

private:
	Factory* m_factory = nullptr;

	RenderDevice* m_renderDevice = nullptr;

	CommandContext* m_commandContext = nullptr;

	PipelineStateObject* m_pipelineStateObject = nullptr;

	SwapChain* m_swapChain = nullptr;

	ID3D12CommandQueue* m_queue = nullptr;

	Descriptors* m_desc = nullptr;

	RenderTarget* m_renderTarget = nullptr;

	Fence* m_fence = nullptr;

	Mesh* m_quadMesh = nullptr;

	ConstantBuffer<CbPass>* m_passCB = nullptr;
	ConstantBuffer<CbPass>* m_passUICB = nullptr;
	ConstantBuffer<CbParticle>* m_particleCB = nullptr;
	ConstantBuffer<CbPostProcess>* m_postProcessCB = nullptr;

	ImageLoader* m_imageLoader = nullptr;

	Vector<ConstantBuffer<CbPerObject>*> m_instanceCB;

	int m_instanceCbIndex = 0;

	Matrix4x4f m_world;
	Camera* m_camera = nullptr;
	Transform* m_cameraTransform = nullptr;

	Light* m_ambientLight = nullptr;

	Vector<Light*> m_dirLight;
	Vector<Light*> m_pointLight;
	Vector<Light*> m_spotLight;

	ID3D12Resource* m_lightBuffer = nullptr;
	char* m_lightMapped = nullptr;
	D3D12_CPU_DESCRIPTOR_HANDLE* m_lightSrvCpuHandle = nullptr;
	D3D12_GPU_DESCRIPTOR_HANDLE* m_lightSrvGpuHandle = nullptr;

	// Directional shadow map
	ID3D12Resource* m_shadowMap = nullptr;
	D3D12_CPU_DESCRIPTOR_HANDLE* m_shadowDsvHandle = nullptr;
	D3D12_CPU_DESCRIPTOR_HANDLE* m_shadowSrvCpuHandle = nullptr;
	D3D12_GPU_DESCRIPTOR_HANDLE* m_shadowSrvGpuHandle = nullptr;
	D3D12_RESOURCE_STATES m_shadowState = D3D12_RESOURCE_STATE_COMMON;

	// Spot shadow map
	ID3D12Resource* m_spotShadowMap = nullptr;
	D3D12_CPU_DESCRIPTOR_HANDLE* m_spotShadowDsvHandle = nullptr;
	D3D12_CPU_DESCRIPTOR_HANDLE* m_spotShadowSrvCpuHandle = nullptr;
	D3D12_GPU_DESCRIPTOR_HANDLE* m_spotShadowSrvGpuHandle = nullptr;
	D3D12_RESOURCE_STATES m_spotShadowState = D3D12_RESOURCE_STATE_COMMON;

	// Point shadow map (cube depth: 6 slices)
	ID3D12Resource* m_pointShadowMap = nullptr;
	D3D12_CPU_DESCRIPTOR_HANDLE m_pointShadowDsvHandles[6] = {};
	D3D12_CPU_DESCRIPTOR_HANDLE* m_pointShadowSrvCpuHandle = nullptr;
	D3D12_GPU_DESCRIPTOR_HANDLE* m_pointShadowSrvGpuHandle = nullptr;
	D3D12_RESOURCE_STATES m_pointShadowState = D3D12_RESOURCE_STATE_COMMON;

	D3D12_VIEWPORT m_shadowViewport = {};
	D3D12_RECT m_shadowScissor = {};
	D3D12_VIEWPORT m_spotShadowViewport = {};
	D3D12_RECT m_spotShadowScissor = {};
	D3D12_VIEWPORT m_pointShadowViewport = {};
	D3D12_RECT m_pointShadowScissor = {};
	uint32 m_shadowSize = 2048;

	UnOrderedMap<WString, Texture*> m_textureCache;

	uint32 m_nextDescriptorIndex = 2048;

	Texture* CreateTextureResource(const WString _path);

	bool CreateLightBuffer();
	bool CreateShadowMap();
	bool CreateSpotShadowMap();
	bool CreatePointShadowMap();

	bool AllocateDescriptorRange(uint32 _count, uint32& _startIndex);

	void CreateStructuredBuffer(uint32_t _numElements, uint32_t _stride, ID3D12Resource** _buffer, bool _isAppendConsume);
	void CreateCounterBuffer(ID3D12Resource** _counterBuffer);
	void CreateParticleUAVs(ParticleSystemResource* _res, uint32_t _maxParticles);
	void CreateParticleSRV(ParticleSystemResource* _res, uint32_t _maxParticles);
	void InitializeFreeList(ParticleSystemResource* _res, uint32_t _maxParticles);

	bool FlushCommandQueue();

	void HardInit();
	bool InitQueue();

	void BeginShadowPass();
	void EndShadowPass();

	CbPass m_cachedPassCb = {};
};
