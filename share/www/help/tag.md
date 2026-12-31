#! Tags

The tag is a way of binding leafs, atoms, and other similar user-generated information back to a single point of reference.  Tags can be specific plots, stories, etc -- it's up to the user to determine how these are to be exploited.

## Example

One lantern goes dark at [Lantern Harbor](leaf.md) and the last ferry never arrives. Use a tag to keep the harbor and its keeper together while you work out what happened.

Start with ``harbor.y`` from the leaf example. Keep the attributes flush left and end each file with a newline.

Create a ``.tags`` folder alongside ``.yquill`` if needed. Save the following as ``.tags/ferry.tag``.

    name    The Missing Ferry

The tag key is the filename without ``.tag``. In ``harbor.y``, add this line just below ``%brief``, before the blank line.

    %tag    ferry

Save the following as ``keeper.y`` alongside ``harbor.y``.

    %title  The Lantern Keeper
    %tag    ferry

    The keeper swears every lantern was lit.

After the scan, open ``/api/leafs?tag=ferry`` on your server. Look for both ``Lantern Harbor`` and ``The Lantern Keeper`` in the results.

## Files

All tags are defined in the tags folder (<tt>/.tags</tt>), and they have a corresponding <tt>*.tag</tt> file extension.  This file follows the standard format, however, context is not currently supported.

### Tag Name Attribute

    name    (Name of the tag)
    
This attribute defines the proper name for the tag, this can correct for capitalization, and/or characters not available on the filesystem.  Alternatively, it can be a full name, whereas it's easier to write a shorter name in all the files.

*SINGLE* use only, others will be ignored


### Brief Description Attribute

    brief   (Description)
    
This is a brief one-liner description for what this tag is about (story, capability, etc).

*SINGLE* use only, others will be ignored

### Short Notes Attribute

    notes   (Notes)
    
These are brief explanatory notes to help remember what this tag is for.  Again, one line.

*SINGLE* use only, others will be ignored

### Reference Leaf Attribute

    leaf    (key)
    
This attribute allows for the tag to be tied back to a specific leaf wiki page.

*SINGLE* use only, others will be ignored


