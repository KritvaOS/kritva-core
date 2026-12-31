//==============================================================================
// Copyright (c) 2026 Kritva Robotics Private Limited.
// SPDX-License-Identifier: Apache-2.0
//
// File        : json_reader.hpp
// Description : Test-only JSON reader for the conformance vectors. Core production code has no JSON parser.
//
// Component   : Kritva Core
// Module      : Security Reference
// Layer       : Core Foundation
//
// Requirements: CORE-SECIF-007
// API         : CORE-TEST-SECURITY
//
// Author      : KritvaOS Core Team
// Created     : 31-12-2026
//==============================================================================

#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace kritva::core::security::test {

/// A JSON value. Members keep their order and their duplicates, because a repeated member name must be
/// rejected and not silently merged. A number keeps its text.
struct JsonMember;
struct Json {
    enum class Type { NIL, BOOLEAN, NUMBER, STRING, ARRAY, OBJECT };
    Type type{Type::NIL};
    bool boolean{false};
    std::string text;                                        // STRING (decoded, UTF-8) or NUMBER (as written)
    std::vector<Json> items;
    std::vector<JsonMember> members;

    [[nodiscard]] const Json* find(std::string_view name) const;
};
struct JsonMember {
    std::string name;
    Json value;
};

inline const Json* Json::find(std::string_view name) const {
    for (const JsonMember& member : members) if (member.name == name) return &member.value;
    return nullptr;
}

/// RFC 8259, whole text, nesting up to 32. Returns nullopt for anything else.
class JsonReader {
public:
    [[nodiscard]] static std::optional<Json> parse(std::string_view text) {
        JsonReader reader{text};
        Json value;
        if (!reader.value(value, 0)) return std::nullopt;
        reader.space();
        if (reader.at_ != text.size()) return std::nullopt;
        return value;
    }

private:
    explicit JsonReader(std::string_view text) : text_(text) {}

    [[nodiscard]] char peek() const { return at_ < text_.size() ? text_[at_] : '\0'; }
    bool take(char c) { if (at_ >= text_.size() || text_[at_] != c) return false; ++at_; return true; }
    bool word(std::string_view w) { if (text_.substr(at_, w.size()) != w) return false; at_ += w.size(); return true; }
    void space() { while (peek() == ' ' || peek() == '\t' || peek() == '\n' || peek() == '\r') ++at_; }
    static bool digit(char c) { return c >= '0' && c <= '9'; }

    bool value(Json& out, int depth) {
        if (depth > 32) return false;
        space();
        switch (peek()) {
            case 'n': return word("null");
            case 't': out.type = Json::Type::BOOLEAN; out.boolean = true; return word("true");
            case 'f': out.type = Json::Type::BOOLEAN; return word("false");
            case '"': out.type = Json::Type::STRING; return string(out.text);
            case '[': out.type = Json::Type::ARRAY; return array(out, depth);
            case '{': out.type = Json::Type::OBJECT; return object(out, depth);
            default: out.type = Json::Type::NUMBER; return number(out.text);
        }
    }

    bool array(Json& out, int depth) {
        ++at_;
        space();
        if (take(']')) return true;
        do {
            out.items.emplace_back();
            if (!value(out.items.back(), depth + 1)) return false;
            space();
        } while (take(','));
        return take(']');
    }

    bool object(Json& out, int depth) {
        ++at_;
        space();
        if (take('}')) return true;
        do {
            space();
            std::string name;
            if (peek() != '"' || !string(name)) return false;
            space();
            if (!take(':')) return false;
            out.members.push_back(JsonMember{std::move(name), Json{}});
            if (!value(out.members.back().value, depth + 1)) return false;
            space();
        } while (take(','));
        return take('}');
    }

    bool number(std::string& out) {
        const std::size_t start = at_;
        take('-');
        if (!take('0')) { if (!digit(peek())) return false; while (digit(peek())) ++at_; }
        if (take('.')) { if (!digit(peek())) return false; while (digit(peek())) ++at_; }
        if (peek() == 'e' || peek() == 'E') {
            ++at_;
            if (peek() == '+' || peek() == '-') ++at_;
            if (!digit(peek())) return false;
            while (digit(peek())) ++at_;
        }
        out = std::string{text_.substr(start, at_ - start)};
        return true;
    }

    bool hex4(unsigned& out) {
        out = 0;
        for (int i = 0; i < 4; ++i) {
            const char c = peek();
            unsigned d = 0;
            if (digit(c)) d = static_cast<unsigned>(c - '0');
            else if (c >= 'a' && c <= 'f') d = static_cast<unsigned>(c - 'a') + 10;
            else if (c >= 'A' && c <= 'F') d = static_cast<unsigned>(c - 'A') + 10;
            else return false;
            out = out * 16 + d;
            ++at_;
        }
        return true;
    }

    static void utf8(std::string& out, unsigned cp) {
        const auto put = [&out](unsigned byte) { out.push_back(static_cast<char>(static_cast<unsigned char>(byte))); };
        if (cp < 0x80) put(cp);
        else if (cp < 0x800) { put(0xC0 | (cp >> 6)); put(0x80 | (cp & 0x3F)); }
        else if (cp < 0x10000) { put(0xE0 | (cp >> 12)); put(0x80 | ((cp >> 6) & 0x3F)); put(0x80 | (cp & 0x3F)); }
        else { put(0xF0 | (cp >> 18)); put(0x80 | ((cp >> 12) & 0x3F)); put(0x80 | ((cp >> 6) & 0x3F)); put(0x80 | (cp & 0x3F)); }
    }

    bool string(std::string& out) {
        ++at_;
        while (at_ < text_.size()) {
            const char c = text_[at_++];
            if (c == '"') return true;
            if (static_cast<unsigned char>(c) < 0x20) return false;
            if (c != '\\') { out.push_back(c); continue; }
            if (at_ >= text_.size()) return false;
            switch (text_[at_++]) {
                case '"': out.push_back('"'); break;
                case '\\': out.push_back('\\'); break;
                case '/': out.push_back('/'); break;
                case 'b': out.push_back('\b'); break;
                case 'f': out.push_back('\f'); break;
                case 'n': out.push_back('\n'); break;
                case 'r': out.push_back('\r'); break;
                case 't': out.push_back('\t'); break;
                case 'u': {
                    unsigned cp = 0;
                    if (!hex4(cp)) return false;
                    if (cp >= 0xD800 && cp <= 0xDBFF) {
                        unsigned low = 0;
                        if (!word("\\u") || !hex4(low) || low < 0xDC00 || low > 0xDFFF) return false;
                        cp = 0x10000 + ((cp - 0xD800) << 10) + (low - 0xDC00);
                    } else if (cp >= 0xDC00 && cp <= 0xDFFF) {
                        return false;
                    }
                    utf8(out, cp);
                    break;
                }
                default: return false;
            }
        }
        return false;
    }

    std::string_view text_;
    std::size_t at_{0};
};

} // namespace kritva::core::security::test
