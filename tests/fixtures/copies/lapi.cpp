static uint32_t nativememberflags(const lua_ClassMember& member, bool istrait)
{
    int flags = member.flags;
    int placement = memberplacement(member);
    uint32_t bits = 0;
    if (flags & LUA_CLASSMEMBER_PRIVATE)
        bits |= LBC_CLASSMEMBER_PRIVATE;
    if (flags & LUA_CLASSMEMBER_CONST)
        bits |= LBC_CLASSMEMBER_CONST;
    if (flags & LUA_CLASSMEMBER_FINAL)
        bits |= LBC_CLASSMEMBER_FINAL;
    if (flags & LUA_CLASSMEMBER_EXPECTED)
        bits |= LBC_CLASSMEMBER_EXPECTED;
    if (flags & LUA_CLASSMEMBER_OPTIONAL)
        bits |= LBC_CLASSMEMBER_OPTIONAL;
    if (flags & LUA_CLASSMEMBER_SCOPED)
        bits |= LBC_CLASSMEMBER_SCOPED;
    if (flags & LUA_CLASSMEMBER_METHOD)
        bits |= LBC_CLASSMEMBER_TAKESSELF;
    if (flags & LUA_CLASSMEMBER_CLASSMETHOD)
        bits |= LBC_CLASSMEMBER_TAKESCLASS;
    if (placement & LUA_CLASSMEMBER_OWN)
        bits |= LBC_CLASSMEMBER_OWN;
    if (placement & LUA_CLASSMEMBER_CLASSES)
        bits |= LBC_CLASSMEMBER_CLASSES;
    if (placement & LUA_CLASSMEMBER_OBJECTS)
        bits |= LBC_CLASSMEMBER_OBJECTS;
    if (placement & LUA_CLASSMEMBER_TRAITS)
        bits |= LBC_CLASSMEMBER_TRAITS;
    // Luwu Tags (rfcs/tags.md): `shared` in a trait includes the tags that implement it
    if (istrait && placement == LUA_CLASSMEMBER_SHARED)
        bits |= LBC_CLASSMEMBER_TAGS;
    return bits;
}
