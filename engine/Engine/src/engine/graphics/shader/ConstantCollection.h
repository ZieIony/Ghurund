#pragma once

#include "BufferConstant.h"
#include "CubeMapConstant.h"
#include "TextureConstant.h"
#include "ValueConstant.h"

#include "core/object/Noncopyable.h"

namespace Ghurund::Engine {
    using namespace Ghurund::Core;

    class ConstantCollection:public Noncopyable {
    protected:
        List<BufferConstant> bufferConstants;
        List<TextureConstant> textureConstants;
        List<CubeMapConstant> cubeMapConstants;
        List<TextureConstant> uavConstants;

    public:
        ConstantCollection() {}

        inline const List<BufferConstant>& getBufferConstants() const {
            return bufferConstants;
        }

        __declspec(property(get = getBufferConstants)) const List<BufferConstant>& BufferConstants;

        inline BufferConstant* getBufferConstant(const AString& name) const {
            size_t index = bufferConstants.find([&](const BufferConstant& constant) { return constant.name == name; });
            if (index != bufferConstants.Size)
                return &bufferConstants[index];
            return nullptr;
        }

        inline const List<TextureConstant>& getTextureConstants() const {
            return textureConstants;
        }

        __declspec(property(get = getTextureConstants)) const List<TextureConstant>& TextureConstants;

        inline TextureConstant* getTextureConstant(const AString& name) const {
            size_t index = textureConstants.find([&](const TextureConstant& constant) { return constant.name == name; });
            if (index != textureConstants.Size)
                return &textureConstants[index];
            return nullptr;
        }

        inline const List<CubeMapConstant>& getCubeMapConstants() const {
            return cubeMapConstants;
        }

        __declspec(property(get = getCubeMapConstants)) const List<CubeMapConstant>& CubeMapConstants;

        inline CubeMapConstant* getCubeMapConstant(const AString& name) const {
            size_t index = cubeMapConstants.find([&](const CubeMapConstant& constant) { return constant.name == name; });
            if (index != cubeMapConstants.Size)
                return &cubeMapConstants[index];
            return nullptr;
        }

        inline const List<TextureConstant>& getUAVConstants() const {
            return textureConstants;
        }

        __declspec(property(get = getUAVConstants)) const List<TextureConstant>& UAVConstants;
    };
}
