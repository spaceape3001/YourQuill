////////////////////////////////////////////////////////////////////////////////
//
//  YOUR QUILL
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <yq/mithril/id/Id.hpp>
#include <yq/typedef/expected.hpp>
#include <functional>

/*
    This is implementing a simple query language for web queries.
    
    ie.
    
    tag=1+2+3  (want things tagged with 1 and 2 and 3 )
    
    vs
    
    tag=1-2 (want things tagged with 1 but not 2
    
    vs
    
    tag=1|2|3 (want things tagged with 1 or 2 or 3)
    
    vs
    
    tag = 1^2 (want thing tagged with 1 or 2 but not both)
    
    note... keys are permissible too...
*/

namespace yq::mithril::idQL {
    enum class OpCode : uint8_t {
        NONE,
        EVAL,
        OR,
        AND,
        NOT,
        XOR
    };

    enum class TokenType  : uint8_t {
        NONE,
        ARG,
        OPEN,
        CLOSE,
        XOR = 16,
        AND,
        OR,
        NOT
    };
    
    struct Token {
        std::string_view    arg;
        TokenType           type    = TokenType::NONE;
        uint8_t             pri     = 0;
    };
    
    struct Instruction {
        id_t        arg = 0;
        OpCode      op  = OpCode::NONE;
    };
    
    Token   parse_token(std::string_view sv);
    
    using IdLookupFN    = std::function<id_t(std::string_view)>;
    using IdTestFN      = std::function<bool(id_t)>;

    std::error_code compile(std::vector<Instruction>&, std::string_view, IdLookupFN);

    struct Expression {
        std::vector<Instruction>    instructions;
        bool                        good        = false;
        
        Expression();
        Expression(std::string_view, IdLookupFN);
        ~Expression();
        
        boolean_x   test(IdTestFN) const;
    };

    boolean_x   evaluate(const std::vector<Instruction>&, IdTestFN);
}
