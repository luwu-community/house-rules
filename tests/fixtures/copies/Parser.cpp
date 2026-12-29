uint8_t classInheritBits(const AstClassInheritPattern& pattern, bool isTrait)
{
    const uint8_t onValue = AstClassInherit_Own | AstClassInherit_Classes;

    uint8_t bits = pattern.bits;
    if (!isTrait && (bits & onValue) != 0)
        bits |= onValue;

    return bits;
}

std::optional<AstClassMemberPlacement> classPlacementOfPattern(uint8_t bits)
{
    // Luwu Tags (rfcs/tags.md): `shared` is `inherit(own & classes & objects & tags)`
    const uint8_t shared = AstClassInherit_Own | AstClassInherit_Classes | AstClassInherit_Objects | (FFlag::DebugLuwuTags ? AstClassInherit_Tags : 0);
    if (bits == shared)
        return AstClassMemberPlacement::Shared;

    switch (bits)
    {
    case AstClassInherit_Objects:
        return AstClassMemberPlacement::Default;
    case AstClassInherit_Own:
        return AstClassMemberPlacement::TraitOnly;
    case AstClassInherit_Own | AstClassInherit_Classes:
        return AstClassMemberPlacement::Static;
    default:
        return std::nullopt;
    }
}

std::string classInheritPatternText(const AstClassInheritPattern& pattern)
{
    std::string text = "inherit(";
    for (const AstClassInheritWordAt& word : pattern.words)
    {
        if (word.ampersandLocation)
            text += " & ";
        text += toString(word.word);
    }
    return text + ")";
}

std::string classInheritPatternWithout(const AstClassInheritPattern& pattern, AstClassInheritWord removed)
{
    std::string words;
    for (const AstClassInheritWordAt& word : pattern.words)
    {
        if (word.word == removed)
            continue;
        if (!words.empty())
            words += " & ";
        words += toString(word.word);
    }
    return words.empty() ? std::string() : "inherit(" + words + ")";
}
