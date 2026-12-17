#include <gtest/gtest.h>
#include "IncludeAnalyzer.h"
#include <stdexcept>
#include <cstdio>
#include <fstream>

using namespace std;

TEST(TrimTest, Spaces) {
    EXPECT_EQ(trim("  vector"), "vector");
    EXPECT_EQ(trim("vector  "), "vector");
    EXPECT_EQ(trim("  vector  "), "vector");
    EXPECT_EQ(trim("   "), "");
    EXPECT_EQ(trim(""), "");
}

TEST(ExtractHeaderTest, Includes) {
    EXPECT_EQ(extractHeader("#include <iostream>"), "iostream");
    EXPECT_EQ(extractHeader("#include \"utils.h\""), "utils.h");
    EXPECT_EQ(extractHeader("  # include <vector>"), "vector");
    EXPECT_EQ(extractHeader("int a = 5;"), "");
    EXPECT_EQ(extractHeader("#include <vector"), "");
}

TEST(RemoveCommentsTest, Comments) {
    bool inBlockComment = false;

    EXPECT_EQ(removeComments("abc//comment", inBlockComment), "abc");
    EXPECT_EQ(removeComments("a/*comment*/b", inBlockComment), "a b");

    EXPECT_EQ(removeComments("abc/*comment", inBlockComment), "abc ");
    EXPECT_TRUE(inBlockComment);

    EXPECT_EQ(removeComments("comment*/xyz", inBlockComment), "xyz");
    EXPECT_FALSE(inBlockComment);
}

TEST(ForbiddenHeadersTest, Comparison) {
    vector<string> found = {"iostream", "fstream", "vector"};
    set<string> allowed = {"iostream", "vector"};

    vector<string> expected = {"fstream"};

    EXPECT_EQ(findForbiddenHeaders(found, allowed), expected);
}

TEST(LoadAllowedHeadersTest, MissingFile) {
    EXPECT_THROW(loadAllowedHeaders("nonexistent_file_123.txt"),
                 runtime_error);
}

TEST(LoadAllowedHeadersTest, ReadingFile) {
    ofstream file("test_allowed.txt");

    ASSERT_TRUE(file.is_open());

    file << "iostream\n";
    file << "  vector  \n";
    file << "iostream\n";
    file << "\n";

    file.close();

    set<string> expected = {"iostream", "vector"};

    EXPECT_EQ(loadAllowedHeaders("test_allowed.txt"), expected);

    remove("test_allowed.txt");
}

TEST(ExtractHeadersTest, ReadingFile) {
    ofstream file("test_source.cpp");

    ASSERT_TRUE(file.is_open());

    file << "#include <iostream>\n";
    file << "// #include <fstream>\n";
    file << "/*\n";
    file << "#include <map>\n";
    file << "*/\n";
    file << "#include \"utils.h\"\n";
    file << "# include <vector>\n";

    file.close();

    vector<string> expected = {
        "iostream", "utils.h", "vector"
    };

    EXPECT_EQ(extractHeaders("test_source.cpp"), expected);

    remove("test_source.cpp");
}

TEST(ExtractHeadersTest, MissingFile) {
    EXPECT_THROW(
        extractHeaders("nonexistent_file_123.cpp"),
        runtime_error
    );
}