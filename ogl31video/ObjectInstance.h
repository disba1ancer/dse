/*
 * ObjectInstance.h
 *
 *  Created on: 28 февр. 2020 г.
 *      Author: disba1ancer
 */

#ifndef SUBSYS_GL31_IMPL_OBJECTINSTANCE_H_
#define SUBSYS_GL31_IMPL_OBJECTINSTANCE_H_

#include <memory>
#include <dse/core/scene2.h>
#include "MeshInstance.h"
#include "MaterialInstance.h"
#include <cstdint>

namespace dse::ogl31rbe {

class RenderOpenGL31_impl;

class ObjectInstance {
    core::ISceneObject* object;
    std::shared_ptr<MeshInstance> mesh;
	glwrp::UniformBuffer ubo;
    bool invalid:1 = true;
    bool removed:1 = true;
	std::unordered_map<unsigned, std::unique_ptr<MaterialInstance, MaterialInstance::Deleter>> materials;
public:
    ObjectInstance();
	void Reload(RenderOpenGL31_impl* render);
	void CheckAndSync(RenderOpenGL31_impl* render);
	auto GetMeshInstance() const -> MeshInstance*;
	auto GetMaterialInstance(RenderOpenGL31_impl* render, unsigned index) -> MaterialInstance*;
	auto GetUBO() -> glwrp::UniformBuffer&;
    void Invalidate();
    void SetupObject(core::ISceneObject* object);
    void Remove();
    bool IsRemoved();
};

} // namespace dse::ogl31rbe

#endif /* SUBSYS_GL31_IMPL_OBJECTINSTANCE_H_ */
