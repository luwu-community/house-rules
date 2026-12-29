impl Table {
    pub(crate) fn get_protected<V: FromLua>(&self, name: impl IntoLua) -> Result<V> {
        let guard = self.0.lua.lock();
        let state = guard.state();
        unsafe {
            let _sg = StackGuard::new(state);
            check_stack(state, 4)?;

            guard.push_ref_at(&self.0, state);
            name.push_into_specified_stack(&guard, state)?;
            protect_lua!(state, 2, 1, fn(state) ffi::lua_gettable(state, -2))?;

            V::from_specified_stack(-1, &guard, state)
        }
    }
}
