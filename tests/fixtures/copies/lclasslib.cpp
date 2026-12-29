static void pushplacement(lua_State* L, const LuauClass* owner, uint32_t offset)
{
    uint32_t placement = placementof(owner, offset);
    if (placement == LBC_CLASSMEMBER_OWN)
        return lua_pushliteral(L, "own");
    if (placement == Luau::kClassMemberStatic)
        return lua_pushliteral(L, "static");
    if (placement == Luau::kClassMemberShared)
        return lua_pushliteral(L, "shared");

    LUAU_ASSERT(placement != 0);
    luaL_Strbuf buffer;
    luaL_buffinit(L, &buffer);
    luaL_addstring(&buffer, "inherit(");
    bool first = true;
    for (const auto& word : Luau::kClassMemberPlacementWords)
    {
        if (!(placement & word.bit))
            continue;
        if (!first)
            luaL_addstring(&buffer, " & ");
        luaL_addstring(&buffer, word.word);
        first = false;
    }
    luaL_addchar(&buffer, ')');
    luaL_pushresult(&buffer);
}
