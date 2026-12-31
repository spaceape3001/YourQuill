################################################################################
##
##  YOUR QUILL
##
################################################################################

project(yq_mithril)

add_library(${PROJECT_NAME} SHARED

    class/ClassGraph.cpp
    id/IdQL.cpp

    directories.cpp

	atom/atom.cpp
    attribute/attribute.cpp
    
    auth/Authentication.cpp
    auth/AutoAccept.cpp
    auth/AutoReject.cpp
    auth/Simple.cpp
    
    bit/Context.cpp
    bit/Copyright.cpp
    bit/Policy.cpp
    
    book/book.cpp
    category/category.cpp
    character/character.cpp
    class/class.cpp
    db/DBUtils.cpp
    directory/directory.cpp
    document/document.cpp
    doodle/doodle.cpp
    entity/entity.cpp
    enum/enums.cpp
    event/event.cpp
    field/field.cpp
    file/FileSpec.cpp
    folder/folder.cpp
    fragment/fragment.cpp
    game/game.cpp
    graphviz/graphviz.cpp
    group/group.cpp
    html/Html.cpp
    html/Post.cpp
    html/XEntry.cpp
    id/id.cpp
    id/id_auto.cpp
    image/image.cpp
    io/StdObject.cpp
    ipc/DirWatcher.cpp
    ipc/ipcSocket.cpp
    leaf/leaf.cpp
    meta/meta.cpp
    novel/novel.cpp
    notify/notify.cpp
    organization/organization.cpp
    place/place.cpp
    quill/quill.cpp
    root/root.cpp
    rule/Action.cpp
    rule/Constraint.cpp
    rule/Rule.cpp
    rule/Trigger.cpp
    style/style.cpp
    tag/tag.cpp
    thing/thing.cpp
    user/user.cpp
    util/Markdown.cpp
    value/value.cpp
    web/PageTemplate.cpp
    web/Template.cpp
    web/TypedBytes.cpp
    web/VarTemplate.cpp
    web/WebAdapters.cpp
    web/WebAutoClose.cpp
    web/WebContext.cpp
    web/WebHtml.cpp
    web/WebImage.cpp
    web/WebPage.cpp
    web/WebRedirect.cpp
    web/WebRepo.cpp
    web/WebTemplate.cpp
    web/WebVariable.cpp
    web/web_unity.cpp
    
    wksp/CacheQuery.cpp
    wksp/CacheStatement.cpp
    wksp/Workspace.cpp

    #all_meta.cpp
)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        yq_core
        yq_keyv
        yq_net
        yq_process
        yq_sql
        yq_xml
        
    PRIVATE
        yq_asio
        #${ImageMagick_LIBRARIES}
)

target_include_directories(${PROJECT_NAME}
    PUBLIC
        ${YQUILL_API_DIR}
    #PRIVATE
        #${ImageMagick_INCLUDE_DIRS}
)

target_compile_definitions(${PROJECT_NAME}
    PRIVATE
        -DDEV_BUILD=1
        "-DYQ_BUILD_ROOT=\"${YQ_UNIVERSE_BUILD_ROOT}\"" 
        "-DYQ_SHARE_DIRS=\"${YQ_UNIVERSE_SHARE_DIR}\"" 
)

LinkTest(${PROJECT_NAME})

