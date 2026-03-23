/**
 * @file file.hpp
 * @brief 파일 핸들 + 파일시스템 조작 API
 *
 * 사용 예:
 *
 *   file f("hello.txt");
 *
 *   // 읽기
 *   for (auto& line : f) { ... }        // range-for (줄 단위)
 *   f >> buffer;                        // 줄 단위로 읽어서 buffer에 저장
 *   auto all = f.all();                 // 전체 줄 목록
 *
 *   // 쓰기 (기본: 이어쓰기)
 *   f << "hello\n";                 // 이어쓰기
 *
 *   // 검색
 *   auto pos  = f.search("error").case_insensitive().first();
 *   auto all  = f.search("TODO").all();
 *   bool has  = f.search("deprecated").case_insensitive().exists();
 *
 *   // 메타
 *   auto& m = f.meta();
 *   m.path, m.name, m.stem, m.ext, m.size
 *
 *   // 파일 조작
 *   f.rename("world.txt");
 *   f.move("backup/");
 *
 *   // 파일시스템 유틸
 *   fcommand::create("new.txt");
 *   fcommand::rename("a.txt", "b.txt");
 *   fcommand::move("b.txt", "dir/");
 *   fcommand::copy("b.txt", "dir/c.txt");
 *   fcommand::remove("dir/c.txt");
 */

#pragma once

#include <string>
#include <string_view>
#include <vector>
#include <optional>
#include <cstddef>

// ─────────────────────────────────────────────────────────────────────────────
// file_meta: 파일 메타데이터 (file::meta()가 const 참조로 반환)
// ─────────────────────────────────────────────────────────────────────────────
struct file_meta {
    std::string path;   // 전체 경로       "dir/hello.txt"
    std::string name;   // 파일명          "hello.txt"
    std::string stem;   // 확장자 제외     "hello"
    std::string ext;    // 확장자          ".txt"
    std::size_t size;   // 바이트 크기
};

// ─────────────────────────────────────────────────────────────────────────────
// search_result: 검색 한 건의 결과
// ─────────────────────────────────────────────────────────────────────────────
struct search_result {
    std::size_t offset;     // 파일 내 바이트 오프셋
    std::size_t line;       // 줄 번호 (1-based)
    std::size_t column;     // 열 번호 (1-based)
    std::string line_text;  // 해당 줄 전체 텍스트
};

// ─────────────────────────────────────────────────────────────────────────────
// search_builder: f.search("pattern")이 반환하는 빌더 객체
// ─────────────────────────────────────────────────────────────────────────────
class search_builder {
public:
    explicit search_builder(std::string_view path, std::string pattern);

    // ── 옵션 ─────────────────────────────────────────────────────────────────

    search_builder& case_insensitive();
    search_builder& whole_word();

    // ── 종결 ─────────────────────────────────────────────────────────────────

    std::optional<search_result>   first()      const;
    std::vector<search_result>     all()        const;
    std::optional<std::string>     first_line() const;
    std::size_t                    count()      const;
    bool                           exists()     const;

private:
    std::string path_;
    std::string pattern_;
    bool        case_insensitive_ = false;
    bool        whole_word_       = false;
};

// ─────────────────────────────────────────────────────────────────────────────
// file
// ─────────────────────────────────────────────────────────────────────────────
class file {
public:
    explicit file(std::string_view path);

    // ── 읽기 ─────────────────────────────────────────────────────────────────

    // 줄 전체 목록 반환
    std::vector<std::string> all() const;

    // 한 줄 읽기 (cin >> var 관례와 동일)
    // std::string line; f >> line;
    file& operator>>(std::string& out);

    // range-for 지원 (줄 단위 순회)
    struct line_iterator {
        // 구현 내부 — begin/end/operator++ 등
    };
    line_iterator begin();
    line_iterator end();



    // ── 쓰기 ─────────────────────────────────────────────────────────────────

    // 파일 끝에 이어씀. f << "hello\n" << "world\n"; 체이닝 가능.
    file& operator<<(std::string_view content);

    // ── 검색 ─────────────────────────────────────────────────────────────────

    search_builder search(std::string_view pattern) const;

    // ── 메타 ─────────────────────────────────────────────────────────────────

    const file_meta& meta() const;

private:
    file_meta meta_;
};

// ─────────────────────────────────────────────────────────────────────────────
// fcommand
// ─────────────────────────────────────────────────────────────────────────────
namespace fcommand {

    void        create(std::string_view path);
    void        remove(std::string_view path);
    void        rename(std::string_view path, std::string_view new_name);
    void        move  (std::string_view path, std::string_view dest_dir);
    void        copy  (std::string_view src,  std::string_view dest);

    bool        exists(std::string_view path);

} // namespace fcommand
