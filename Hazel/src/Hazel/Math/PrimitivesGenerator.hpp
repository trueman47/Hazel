#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <utility>
#include <vector>

namespace Hazel::PrimitivesGenerator
{
    using MeshData = std::pair<std::vector<float>, std::vector<std::uint32_t>>;

    constexpr float Pi = 3.14159265358979323846f;

    // Vertex layout: position (x, y, z), normal (nx, ny, nz).
    // Each vertex therefore occupies six floats.

    static MeshData CreatePlane(
        float width = 1.0f,
        float height = 1.0f,
        int widthSegments = 1,
        int heightSegments = 1)
    {
        widthSegments = std::max(1, widthSegments);
        heightSegments = std::max(1, heightSegments);

        const float halfWidth = width / 2.0f;
        const float halfHeight = height / 2.0f;
        const int gridX1 = widthSegments + 1;
        const int gridY1 = heightSegments + 1;
        const float segmentHeight = height / heightSegments;
        const float segmentWidth = width / widthSegments;

        std::vector<float> vertices;
        std::vector<std::uint32_t> indices;

        for (int iy = 0; iy < gridY1; ++iy)
        {
            const float y = iy * segmentHeight - halfHeight;
            for (int ix = 0; ix < gridX1; ++ix)
            {
                const float x = ix * segmentWidth - halfWidth;
                vertices.insert(vertices.end(), {
                    x, -y, 0.0f,
                    0.0f, 0.0f, 1.0f
                });
            }
        }

        for (int iy = 0; iy < heightSegments; ++iy)
        {
            for (int ix = 0; ix < widthSegments; ++ix)
            {
                const auto a = static_cast<std::uint32_t>(ix + gridX1 * iy);
                const auto b = static_cast<std::uint32_t>(ix + gridX1 * (iy + 1));
                const auto c = static_cast<std::uint32_t>(ix + 1 + gridX1 * (iy + 1));
                const auto d = static_cast<std::uint32_t>(ix + 1 + gridX1 * iy);

                indices.insert(indices.end(), { a, b, d, b, c, d });
            }
        }

        return { std::move(vertices), std::move(indices) };
    }

    static MeshData CreateCircle(
        float radius = 1.0f,
        int segments = 8,
        float thetaStart = 0.0f,
        float thetaLength = 2.0f * Pi)
    {
        segments = std::max(3, segments);

        std::vector<float> vertices;
        std::vector<std::uint32_t> indices;

        vertices.insert(vertices.end(), {
            0.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f
        });

        for (int s = 0; s <= segments; ++s)
        {
            const float angle = thetaStart + (s / static_cast<float>(segments)) * thetaLength;
            vertices.insert(vertices.end(), {
                radius * std::cos(angle),
                radius * std::sin(angle),
                0.0f,
                0.0f, 0.0f, 1.0f
            });
        }

        for (int i = 1; i <= segments; ++i)
        {
            indices.insert(indices.end(), {
                static_cast<std::uint32_t>(i),
                static_cast<std::uint32_t>(i + 1),
                0u
            });
        }

        return { std::move(vertices), std::move(indices) };
    }

    static MeshData CreateRing(
        float innerRadius = 1.0f,
        float outerRadius = 1.0f,
        int thetaSegments = 8,
        int phiSegments = 1,
        float thetaStart = 0.0f,
        float thetaLength = 2.0f * Pi)
    {
        thetaSegments = std::max(3, thetaSegments);
        phiSegments = std::max(1, phiSegments);

        std::vector<float> vertices;
        std::vector<std::uint32_t> indices;

        float radius = innerRadius;
        const float radiusStep = (outerRadius - innerRadius) / phiSegments;

        for (int j = 0; j <= phiSegments; ++j)
        {
            for (int i = 0; i <= thetaSegments; ++i)
            {
                const float angle = thetaStart + (i / static_cast<float>(thetaSegments)) * thetaLength;
                vertices.insert(vertices.end(), {
                    radius * std::cos(angle),
                    radius * std::sin(angle),
                    0.0f,
                    0.0f, 0.0f, 1.0f
                });
            }
            radius += radiusStep;
        }

        for (int j = 0; j < phiSegments; ++j)
        {
            const int row = j * (thetaSegments + 1);
            for (int i = 0; i < thetaSegments; ++i)
            {
                const auto a = static_cast<std::uint32_t>(row + i);
                const auto b = static_cast<std::uint32_t>(row + i + thetaSegments + 1);
                const auto c = static_cast<std::uint32_t>(row + i + thetaSegments + 2);
                const auto d = static_cast<std::uint32_t>(row + i + 1);
                indices.insert(indices.end(), { a, b, d, b, c, d });
            }
        }

        return { std::move(vertices), std::move(indices) };
    }

    static MeshData CreateXPlane(
        float width = 1.0f,
        float height = 1.0f,
        float depth = 1.0f,
        int heightSegments = 1,
        int depthSegments = 1,
        bool positive = true,
        std::uint32_t numberOfVertices = 0)
    {
        heightSegments = std::max(1, heightSegments);
        depthSegments = std::max(1, depthSegments);

        const int sign = positive ? 1 : -1;
        const int invertedSign = positive ? -1 : 1;
        const float segmentWidth = depth / depthSegments;
        const float segmentHeight = height / heightSegments;
        const float halfWidth = depth / 2.0f;
        const float halfHeight = height / 2.0f;
        const float halfDepth = sign * width / 2.0f;
        const int gridX = depthSegments;
        const int gridY = heightSegments;
        const int gridX1 = gridX + 1;
        const int gridY1 = gridY + 1;

        std::vector<float> vertices;
        std::vector<std::uint32_t> indices;

        for (int iy = 0; iy < gridY1; ++iy)
        {
            const float y = iy * segmentHeight - halfHeight;
            for (int ix = 0; ix < gridX1; ++ix)
            {
                const float x = ix * segmentWidth - halfWidth;
                vertices.insert(vertices.end(), {
                    halfDepth, -y, x * invertedSign,
                    0.0f, 0.0f, static_cast<float>(sign)
                });
            }
        }

        for (int iy = 0; iy < gridY; ++iy)
        {
            for (int ix = 0; ix < gridX; ++ix)
            {
                const auto a = numberOfVertices + static_cast<std::uint32_t>(ix + gridX1 * iy);
                const auto b = numberOfVertices + static_cast<std::uint32_t>(ix + gridX1 * (iy + 1));
                const auto c = numberOfVertices + static_cast<std::uint32_t>(ix + 1 + gridX1 * (iy + 1));
                const auto d = numberOfVertices + static_cast<std::uint32_t>(ix + 1 + gridX1 * iy);
                indices.insert(indices.end(), { a, b, d, b, c, d });
            }
        }

        return { std::move(vertices), std::move(indices) };
    }

    static MeshData CreateYPlane(
        float width = 1.0f,
        float height = 1.0f,
        float depth = 1.0f,
        int widthSegments = 1,
        int depthSegments = 1,
        bool positive = true,
        std::uint32_t numberOfVertices = 0)
    {
        widthSegments = std::max(1, widthSegments);
        depthSegments = std::max(1, depthSegments);

        const int sign = positive ? 1 : -1;
        const int invertedSign = positive ? -1 : 1;
        const float segmentWidth = width / widthSegments;
        const float segmentHeight = depth / depthSegments;
        const float halfWidth = width / 2.0f;
        const float halfHeight = depth / 2.0f;
        const float halfDepth = sign * height / 2.0f;
        const int gridY = depthSegments;
        const int gridX = widthSegments;
        const int gridY1 = gridY + 1;
        const int gridX1 = gridX + 1;

        std::vector<float> vertices;
        std::vector<std::uint32_t> indices;

        for (int iy = 0; iy < gridY1; ++iy)
        {
            const float y = iy * segmentHeight - halfHeight;
            for (int ix = 0; ix < gridX1; ++ix)
            {
                const float x = ix * segmentWidth - halfWidth;
                vertices.insert(vertices.end(), {
                    x, halfDepth, y * invertedSign,
                    0.0f, static_cast<float>(sign), 0.0f
                });
            }
        }

        for (int iy = 0; iy < gridY; ++iy)
        {
            for (int ix = 0; ix < gridX; ++ix)
            {
                const auto a = numberOfVertices + static_cast<std::uint32_t>(ix + gridX1 * iy);
                const auto b = numberOfVertices + static_cast<std::uint32_t>(ix + gridX1 * (iy + 1));
                const auto c = numberOfVertices + static_cast<std::uint32_t>(ix + 1 + gridX1 * (iy + 1));
                const auto d = numberOfVertices + static_cast<std::uint32_t>(ix + 1 + gridX1 * iy);
                indices.insert(indices.end(), { a, b, d, b, c, d });
            }
        }

        return { std::move(vertices), std::move(indices) };
    }

    static MeshData CreateZPlane(
        float width = 1.0f,
        float height = 1.0f,
        float depth = 1.0f,
        int widthSegments = 1,
        int heightSegments = 1,
        bool positive = true,
        std::uint32_t numberOfVertices = 0)
    {
        widthSegments = std::max(1, widthSegments);
        heightSegments = std::max(1, heightSegments);

        const int sign = positive ? 1 : -1;
        const float segmentHeight = height / heightSegments;
        const float segmentWidth = width / widthSegments;
        const float halfWidth = width / 2.0f;
        const float halfHeight = height / 2.0f;
        const float halfDepth = sign * depth / 2.0f;
        const int gridX = widthSegments;
        const int gridY = heightSegments;
        const int gridX1 = gridX + 1;
        const int gridY1 = gridY + 1;

        std::vector<float> vertices;
        std::vector<std::uint32_t> indices;

        for (int iy = 0; iy < gridY1; ++iy)
        {
            const float y = iy * segmentHeight - halfHeight;
            for (int ix = 0; ix < gridX1; ++ix)
            {
                const float x = ix * segmentWidth - halfWidth;
                vertices.insert(vertices.end(), {
                    sign * x, -y, halfDepth,
                    0.0f, 0.0f, static_cast<float>(sign)
                });
            }
        }

        for (int iy = 0; iy < gridY; ++iy)
        {
            for (int ix = 0; ix < gridX; ++ix)
            {
                const auto a = numberOfVertices + static_cast<std::uint32_t>(ix + gridX1 * iy);
                const auto b = numberOfVertices + static_cast<std::uint32_t>(ix + gridX1 * (iy + 1));
                const auto c = numberOfVertices + static_cast<std::uint32_t>(ix + 1 + gridX1 * (iy + 1));
                const auto d = numberOfVertices + static_cast<std::uint32_t>(ix + 1 + gridX1 * iy);
                indices.insert(indices.end(), { a, b, d, b, c, d });
            }
        }

        return { std::move(vertices), std::move(indices) };
    }

    static MeshData CreateBox(
        float width = 1.0f,
        float height = 1.0f,
        float depth = 1.0f,
        int widthSegments = 1,
        int heightSegments = 1,
        int depthSegments = 1)
    {
        std::vector<float> vertices;
        std::vector<std::uint32_t> indices;
        std::uint32_t vertexOffset = 0;

        auto appendFace = [&](MeshData face)
        {
            vertices.insert(vertices.end(), face.first.begin(), face.first.end());
            indices.insert(indices.end(), face.second.begin(), face.second.end());
            vertexOffset += static_cast<std::uint32_t>(face.first.size() / 6);
        };

        appendFace(CreateXPlane(width, depth, height, heightSegments, depthSegments, true, vertexOffset));
        appendFace(CreateXPlane(width, depth, height, heightSegments, depthSegments, false, vertexOffset));
        appendFace(CreateYPlane(width, depth, height, widthSegments, depthSegments, true, vertexOffset));
        appendFace(CreateYPlane(width, depth, height, widthSegments, depthSegments, false, vertexOffset));
        appendFace(CreateZPlane(width, depth, height, widthSegments, heightSegments, true, vertexOffset));
        appendFace(CreateZPlane(width, depth, height, widthSegments, heightSegments, false, vertexOffset));

        return { std::move(vertices), std::move(indices) };
    }

    static MeshData CreateCylinder(
        float radiusTop = 1.0f,
        float radiusBottom = 1.0f,
        float height = 1.0f,
        int radialSegments = 8,
        int heightSegments = 1,
        bool openEnded = false,
        float thetaStart = 0.0f,
        float thetaLength = 2.0f * Pi)
    {
        radialSegments = std::max(3, radialSegments);
        heightSegments = std::max(1, heightSegments);

        std::vector<float> vertices;
        std::vector<std::uint32_t> indices;
        std::vector<std::vector<std::uint32_t>> indexArray;

        const float halfHeight = height / 2.0f;
        const float slope = (radiusBottom - radiusTop) / height;
        std::uint32_t index = 0;

        for (int y = 0; y <= heightSegments; ++y)
        {
            std::vector<std::uint32_t> indexRow;
            const float v = y / static_cast<float>(heightSegments);
            const float radius = v * (radiusBottom - radiusTop) + radiusTop;

            for (int x = 0; x <= radialSegments; ++x)
            {
                const float u = x / static_cast<float>(radialSegments);
                const float theta = u * thetaLength + thetaStart;
                const float sinTheta = std::sin(theta);
                const float cosTheta = std::cos(theta);

                float nx = sinTheta;
                float ny = slope;
                float nz = cosTheta;
                const float normalLength = std::sqrt(nx * nx + ny * ny + nz * nz);
                nx /= normalLength;
                ny /= normalLength;
                nz /= normalLength;

                vertices.insert(vertices.end(), {
                    radius * sinTheta,
                    -v * height + halfHeight,
                    radius * cosTheta,
                    nx, ny, nz
                });

                indexRow.push_back(index++);
            }
            indexArray.push_back(std::move(indexRow));
        }

        for (int x = 0; x < radialSegments; ++x)
        {
            for (int y = 0; y < heightSegments; ++y)
            {
                const auto a = indexArray[y][x];
                const auto b = indexArray[y + 1][x];
                const auto c = indexArray[y + 1][x + 1];
                const auto d = indexArray[y][x + 1];
                indices.insert(indices.end(), { a, b, d, b, c, d });
            }
        }

        auto generateCap = [&](bool isTop)
        {
            const std::uint32_t centerIndexStart = index;
            const float radius = isTop ? radiusTop : radiusBottom;
            const int sign = isTop ? 1 : -1;

            for (int x = 1; x <= radialSegments; ++x)
            {
                vertices.insert(vertices.end(), {
                    0.0f, halfHeight * sign, 0.0f,
                    0.0f, static_cast<float>(sign), 0.0f
                });
                ++index;
            }

            const std::uint32_t centerIndexEnd = index;

            for (int x = 0; x <= radialSegments; ++x)
            {
                const float u = x / static_cast<float>(radialSegments);
                const float theta = u * thetaLength + thetaStart;
                vertices.insert(vertices.end(), {
                    radius * std::sin(theta),
                    halfHeight * sign,
                    radius * std::cos(theta),
                    0.0f, static_cast<float>(sign), 0.0f
                });
                ++index;
            }

            for (int x = 0; x < radialSegments; ++x)
            {
                const auto c = centerIndexStart + static_cast<std::uint32_t>(x);
                const auto i = centerIndexEnd + static_cast<std::uint32_t>(x);

                if (isTop)
                    indices.insert(indices.end(), { i, i + 1, c });
                else
                    indices.insert(indices.end(), { i + 1, i, c });
            }
        };

        if (!openEnded)
        {
            if (radiusTop > 0.0f)
                generateCap(true);
            if (radiusBottom > 0.0f)
                generateCap(false);
        }

        return { std::move(vertices), std::move(indices) };
    }

    static MeshData CreateCone(
        float radius = 1.0f,
        float height = 1.0f,
        int radialSegments = 8,
        int heightSegments = 1,
        bool openEnded = false,
        float thetaStart = 0.0f,
        float thetaLength = 2.0f * Pi)
    {
        return CreateCylinder(0.0f, radius, height, radialSegments, heightSegments,
                              openEnded, thetaStart, thetaLength);
    }

    static MeshData CreateSphere(
        float radius = 1.0f,
        int widthSegments = 32,
        int heightSegments = 16,
        float phiStart = 0.0f,
        float phiLength = 2.0f * Pi,
        float thetaStart = 0.0f,
        float thetaLength = Pi)
    {
        widthSegments = std::max(3, widthSegments);
        heightSegments = std::max(2, heightSegments);

        std::vector<float> vertices;
        std::vector<std::uint32_t> indices;
        std::vector<std::vector<std::uint32_t>> gridList;

        const float thetaEnd = std::min(thetaStart + thetaLength, Pi);
        std::uint32_t index = 0;

        for (int iy = 0; iy <= heightSegments; ++iy)
        {
            std::vector<std::uint32_t> verticesRow;
            const float v = iy / static_cast<float>(heightSegments);

            for (int ix = 0; ix <= widthSegments; ++ix)
            {
                const float u = ix / static_cast<float>(widthSegments);
                const float phi = phiStart + u * phiLength;
                const float theta = thetaStart + v * thetaLength;

                float x = -radius * std::cos(phi) * std::sin(theta);
                float y = radius * std::cos(theta);
                float z = radius * std::sin(phi) * std::sin(theta);

                const float length = std::sqrt(x * x + y * y + z * z);
                const float nx = length > 0.0f ? x / length : 0.0f;
                const float ny = length > 0.0f ? y / length : 1.0f;
                const float nz = length > 0.0f ? z / length : 0.0f;

                vertices.insert(vertices.end(), { x, y, z, nx, ny, nz });
                verticesRow.push_back(index++);
            }
            gridList.push_back(std::move(verticesRow));
        }

        for (int iy = 0; iy < heightSegments; ++iy)
        {
            for (int ix = 0; ix < widthSegments; ++ix)
            {
                const auto a = gridList[iy][ix + 1];
                const auto b = gridList[iy][ix];
                const auto c = gridList[iy + 1][ix];
                const auto d = gridList[iy + 1][ix + 1];

                if (iy != 0 || thetaStart > 0.0f)
                    indices.insert(indices.end(), { a, b, d });

                if (iy != heightSegments - 1 || thetaEnd < Pi)
                    indices.insert(indices.end(), { b, c, d });
            }
        }

        return { std::move(vertices), std::move(indices) };
    }

    static MeshData CreateTorus(
        float radius = 1.0f,
        float tube = 0.4f,
        int radialSegments = 8,
        int tubularSegments = 6,
        float arc = 2.0f * Pi)
    {
        radialSegments = std::max(3, radialSegments);
        tubularSegments = std::max(3, tubularSegments);

        std::vector<float> vertices;
        std::vector<std::uint32_t> indices;

        for (int j = 0; j <= radialSegments; ++j)
        {
            for (int i = 0; i <= tubularSegments; ++i)
            {
                const float u = (i / static_cast<float>(tubularSegments)) * arc;
                const float v = (j / static_cast<float>(radialSegments)) * 2.0f * Pi;

                const float cosV = std::cos(v);
                const float sinV = std::sin(v);
                const float cosU = std::cos(u);
                const float sinU = std::sin(u);

                const float x = (radius + tube * cosV) * cosU;
                const float y = (radius + tube * cosV) * sinU;
                const float z = tube * sinV;

                const float centerX = radius * cosU;
                const float centerY = radius * sinU;
                const float nx0 = x - centerX;
                const float ny0 = y - centerY;
                const float nz0 = z;
                const float normalLength = std::sqrt(nx0 * nx0 + ny0 * ny0 + nz0 * nz0);

                vertices.insert(vertices.end(), {
                    x, y, z,
                    nx0 / normalLength,
                    ny0 / normalLength,
                    nz0 / normalLength
                });
            }
        }

        for (int j = 1; j <= radialSegments; ++j)
        {
            for (int i = 1; i <= tubularSegments; ++i)
            {
                const auto a = static_cast<std::uint32_t>((tubularSegments + 1) * j + i - 1);
                const auto b = static_cast<std::uint32_t>((tubularSegments + 1) * (j - 1) + i - 1);
                const auto c = static_cast<std::uint32_t>((tubularSegments + 1) * (j - 1) + i);
                const auto d = static_cast<std::uint32_t>((tubularSegments + 1) * j + i);

                indices.insert(indices.end(), { a, b, d, b, c, d });
            }
        }

        return { std::move(vertices), std::move(indices) };
    }
}
