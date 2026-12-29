    static uint32_t placementFlags(const AstStatClass* decl, uint8_t bits)
    {
        uint32_t flags = 0;
        if (bits & AstClassInherit_Own)
            flags |= LBC_CLASSMEMBER_OWN;
        if (bits & AstClassInherit_Classes)
            flags |= LBC_CLASSMEMBER_CLASSES;
        if (bits & AstClassInherit_Objects)
            flags |= LBC_CLASSMEMBER_OBJECTS;
        if (bits & AstClassInherit_Traits)
            flags |= LBC_CLASSMEMBER_TRAITS;

        // Luwu Tags (rfcs/tags.md): only a trait keeps `tags`. In a tag class it stands for `objects`.
        if ((bits & AstClassInherit_Tags) && decl->isTrait)
            flags |= LBC_CLASSMEMBER_TAGS;
        else if ((bits & AstClassInherit_Tags) && decl->tagKind != AstTagKind::None)
            flags |= LBC_CLASSMEMBER_OBJECTS;

        if (!decl->isTrait && (flags & LBC_CLASSMEMBER_ONVALUE) != 0)
            flags |= LBC_CLASSMEMBER_ONVALUE;

        return flags;
    }
