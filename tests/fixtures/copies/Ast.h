enum AstClassInheritWord : uint8_t
{
    // `own`: the declaring class or trait value
    AstClassInherit_Own = 1 << 0,
    // `classes`: implementing classes' values. In a class, `own` and `classes` both mean the class value.
    AstClassInherit_Classes = 1 << 1,
    // `objects`: objects
    AstClassInherit_Objects = 1 << 2,
    // `traits`: each trait that needs the declaring one gets a copy
    AstClassInherit_Traits = 1 << 3,
    // Luwu Tags (rfcs/tags.md) `tags`: the tags of implementing tag classes, and tags implementing the trait
    AstClassInherit_Tags = 1 << 4,
};

bool isClassOnlyPlacement(uint8_t bits)
{
    return (bits & (AstClassInherit_Own | AstClassInherit_Classes)) != 0 && (bits & AstClassInherit_Objects) == 0;
}
