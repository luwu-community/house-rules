    void check(
        const AstStatClass* decl,
        const AstClassInheritPattern& pattern,
        bool isField,
        bool takesSelf,
        Position nextWord
    )
    {
        const uint8_t onValue = AstClassInherit_Own | AstClassInherit_Classes;

        // in a class, `own` and `classes` both mean the class value
        uint8_t bits = pattern.bits;
        if (!decl->isTrait && (bits & onValue))
            bits |= onValue;

        std::string written = toString(pattern);

        bool fieldDefault = isField && bits == AstClassInherit_Objects;
        bool methodDefault = !isField && takesSelf && bits == (onValue | AstClassInherit_Objects);
        if (fieldDefault || methodDefault)
        {
            const char* kind = isField ? "a field" : "a method";
            LintWarning* warning = emitWarning(
                *context, LintWarning::Code_PlacementKeyword, pattern.location, "Remove '%s': %s has this placement without it", written.c_str(), kind
            );
            if (warning)
            {
                // one column between the two is a space, and a wider gap can hold a comment
                const Position afterSpace{pattern.location.end.line, pattern.location.end.column + 1};
                const Position end = nextWord == afterSpace ? nextWord : pattern.location.end;
                warning->fixes.push_back({"Remove '" + written + "'", {{Location(pattern.location.begin, end), ""}}});
            }
            return;
        }

        const char* keyword = nullptr;
        if (bits == onValue)
            keyword = "static";
        else if (bits == (onValue | AstClassInherit_Objects))
            keyword = "shared";
        else if (decl->isTrait && bits == AstClassInherit_Own)
            keyword = "own";

        if (keyword)
        {
            LintWarning* warning = emitWarning(
                *context, LintWarning::Code_PlacementKeyword, pattern.location, "Write '%s' here: '%s' is the same placement", keyword, written.c_str()
            );
            suggestReplacing(warning, pattern.location, written, keyword);
        }
    }
