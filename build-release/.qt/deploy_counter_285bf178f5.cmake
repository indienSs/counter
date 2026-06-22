include("/home/user/Desktop/counter/build-release/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/counter-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "/home/user/Desktop/counter/build-release/counter"
    GENERATE_QT_CONF
)
