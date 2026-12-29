impl Class {
    /// Gets a static member of this class by name.
    pub fn get<V: FromLua>(&self, key: impl IntoLua) -> Result<V> {
        let lua = self.0.lua.lock();
        let state = lua.state();
        unsafe {
            let _sg = StackGuard::new(state);
            check_stack(state, 4)?;

            lua.push_ref_at(&self.0, state);
            key.push_into_specified_stack(&lua, state)?;
            protect_lua!(state, 2, 1, fn(state) ffi::lua_gettable(state, -2))?;

            V::from_specified_stack(-1, &lua, state)
        }
    }
}
