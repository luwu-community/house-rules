    static std::string toString(const AstClassInheritPattern& pattern)
    {
        std::string text = "inherit(";
        for (const AstClassInheritWordAt& word : pattern.words)
        {
            if (word.ampersandLocation)
                text += " & ";
            text += Luau::toString(word.word);
        }
        return text + ")";
    }
