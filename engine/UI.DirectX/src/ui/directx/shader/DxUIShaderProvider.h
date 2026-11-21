#pragma once

#include "ui/shader/IUIShaderProvider.h"
#include "engine/directx/rendering/DxGraphicsShader.h"

namespace Ghurund::Engine::DirectX {
    using namespace Ghurund::UI;
    using namespace Ghurund::Engine::DirectX;

    class DxUIShaderProvider:public IUIShaderProvider {
    private:
        ResourceManager& manager;

        inline DxGraphicsShader* load(const WString& fileName) const {
			return manager.load<DxGraphicsShader>(ResourceManager::ENGINE_LIB / FilePath(fileName));
        }

        DxUIShaderProvider& operator=(const DxUIShaderProvider& other) = delete;

    public:
        DxUIShaderProvider(ResourceManager& manager):manager(manager) {}

        virtual DxGraphicsShader* loadInvalid() const override {
            return load(L"/shaders/DirectX/ui/invalid.hlsl");
        }

        virtual DxGraphicsShader* loadControl() const override {
            return load(L"/shaders/DirectX/ui/control.hlsl");
        }

        virtual DxGraphicsShader* loadText() const override {
            return load(L"/shaders/DirectX/ui/text.hlsl");
        }

        virtual DxGraphicsShader* loadShadow() const override {
            return load(L"/shaders/DirectX/ui/shadow.hlsl");
        }
    };
}