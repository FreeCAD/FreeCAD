// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>

#include <Base/FileInfo.h>
#include <Mod/Mesh/App/Core/IO/Reader3MF.h>
#include <Mod/Mesh/App/Core/IO/ReaderOBJ.h>
#include <xercesc/util/PlatformUtils.hpp>
#include <zipios++/fcoll.h>
#include <zipios++/zipoutputstream.h>

class ImporterTest: public ::testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        XERCES_CPP_NAMESPACE::XMLPlatformUtils::Initialize();
    }
};

// NOLINTBEGIN(cppcoreguidelines-*,readability-*)
TEST_F(ImporterTest, Test3MF)
{
    std::string file(DATADIR);
    file.append("/tests/mesh.3mf");

    MeshCore::Reader3MF reader(file);
    EXPECT_EQ(reader.Load(), true);

    std::vector<int> ids = reader.GetMeshIds();
    std::sort(ids.begin(), ids.end());

    EXPECT_EQ(ids.size(), 2);

    const MeshCore::MeshKernel& mesh1 = reader.GetMesh(ids[0]);
    EXPECT_EQ(mesh1.CountPoints(), 8);
    EXPECT_EQ(mesh1.CountEdges(), 18);
    EXPECT_EQ(mesh1.CountFacets(), 12);

    const MeshCore::MeshKernel& mesh2 = reader.GetMesh(ids[1]);
    EXPECT_EQ(mesh2.CountPoints(), 652);
    EXPECT_EQ(mesh2.CountEdges(), 1950);
    EXPECT_EQ(mesh2.CountFacets(), 1300);
}

TEST_F(ImporterTest, Test3MFRejectsExternalDtd)
{
    const std::filesystem::path dtd = Base::FileInfo::getTempFileName();
    std::ofstream(dtd) << R"(<!ENTITY leak "secret">)";
    const std::string path = dtd.generic_string();
    const std::string url = (path.starts_with('/') ? "file://" : "file:///") + path;

    const std::string file = Base::FileInfo::getTempFileName() + ".3mf";
    {
        zipios::ZipOutputStream stream(file);
        stream.putNextEntry("3D/3dmodel.model");
        stream << R"(<!DOCTYPE model SYSTEM ")" << url << R"(">)"
               << R"(<model><resources><object id="1" type="model" name="&leak;"><mesh>)"
               << R"(<vertices><vertex x="0" y="0" z="0"/><vertex x="1" y="0" z="0"/>)"
               << R"(<vertex x="0" y="1" z="0"/></vertices>)"
               << R"(<triangles><triangle v1="0" v2="1" v3="2"/></triangles></mesh></object>)"
               << R"(</resources><build><item objectid="1"/></build></model>)";
        stream.closeEntry();
        stream.close();
    }

    {
        MeshCore::Reader3MF reader(file);
        EXPECT_FALSE(reader.Load());
        EXPECT_TRUE(reader.GetMeshIds().empty());
    }
    std::filesystem::remove(file);
    std::filesystem::remove(dtd);
}

TEST_F(ImporterTest, TestOBJ)
{
    std::string file(DATADIR);
    file.append("/tests/mesh.obj");

    MeshCore::MeshKernel kernel;
    MeshCore::ReaderOBJ reader(kernel, nullptr);
    EXPECT_EQ(reader.Load(file), true);

    EXPECT_EQ(kernel.CountPoints(), 8);
    EXPECT_EQ(kernel.CountFacets(), 12);
}
// NOLINTEND(cppcoreguidelines-*,readability-*)
