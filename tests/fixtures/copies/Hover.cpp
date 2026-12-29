static std::string placementPrefix(
    Luau::AstClassMemberPlacement placement,
    const Luau::AstClassInheritPattern* pattern,
    const std::optional<Luau::Location>& scopedLocation
)
{
    std::string prefix = scopedLocation ? "scoped " : "";

    if (pattern)
    {
        prefix += "inherit(";
        for (size_t i = 0; i < pattern->words.size; i++)
            prefix += std::string(i > 0 ? " & " : "") + Luau::toString(pattern->words.data[i].word);
        return prefix + ") ";
    }

    if (const char* keyword = Luau::toString(placement))
        prefix += std::string(keyword) + " ";
    return prefix;
}
