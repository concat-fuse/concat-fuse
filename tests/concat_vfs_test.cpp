// concat-fuse
// Copyright (C) 2015 Ingo Ruhnke <grumbel@gmail.com>
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.

#include <gtest/gtest.h>

#include <vector>
#include <string>
#include <memory>

#include "simple_directory.hpp"
#include "simple_file.hpp"
#include "concat_vfs.hpp"
#include "util.hpp"

TEST(ConcatVFSTest, entry_cache)
{
  auto vfs = std::make_unique<ConcatVFS>();
  auto root = std::make_unique<SimpleDirectory>();
  {
    auto from_file_dir = std::make_unique<SimpleDirectory>();
    from_file_dir->add_file("control", std::make_unique<SimpleFile>("SimpleFile1"));
    root->add_directory("from-file0", std::move(from_file_dir));
  }
  {
    auto dir = std::make_unique<SimpleDirectory>();
    dir->add_file("control", std::make_unique<SimpleFile>("SimpleFile2"));
    root->add_directory("from-glob0", std::move(dir));
  }
  vfs->set_root(std::move(root));

  EXPECT_TRUE(vfs->lookup("/") != nullptr);
  EXPECT_TRUE(vfs->lookup("/from-glob0") != nullptr);
  EXPECT_TRUE(vfs->lookup("/from-file0") != nullptr);
  EXPECT_TRUE(vfs->lookup("/from-glob0/control") != nullptr);
  EXPECT_TRUE(vfs->lookup("/from-file0/control") != nullptr);
  EXPECT_TRUE(vfs->lookup("/doesnotexist/control") == nullptr);
  EXPECT_TRUE(vfs->lookup("/from-glob0/") == nullptr);
}

TEST(ConcatVFSTest, extension_alias)
{
  std::string const id = "0123456789abcdef0123456789abcdef01234567";

  auto vfs = std::make_unique<ConcatVFS>();
  auto root = std::make_unique<SimpleDirectory>();
  {
    auto dir = std::make_unique<SimpleDirectory>();
    dir->add_file("control", std::make_unique<SimpleFile>("control"));
    dir->add_file(id, std::make_unique<SimpleFile>("data"));
    root->add_directory("from-file0", std::move(dir));
  }
  vfs->set_root(std::move(root));

  Entry* entry = vfs->lookup("/from-file0/" + id);
  ASSERT_TRUE(entry != nullptr);
  EXPECT_EQ(entry, vfs->lookup("/from-file0/" + id + ".vob"));
  EXPECT_EQ(entry, vfs->lookup("/from-file0/" + id + ".tar.gz"));
  EXPECT_EQ(entry, vfs->lookup("/from-file0/" + id + "."));

  EXPECT_TRUE(vfs->lookup("/from-file0/control.vob") == nullptr);
  EXPECT_TRUE(vfs->lookup("/from-file0/" + id + "x.vob") == nullptr);
  EXPECT_TRUE(vfs->lookup("/from-file0/" + id.substr(1) + ".vob") == nullptr);
  EXPECT_TRUE(vfs->lookup("/from-glob0/" + id + ".vob") == nullptr);
  EXPECT_TRUE(vfs->lookup("/from-file0.d/" + id) == nullptr);
}

/* EOF */
