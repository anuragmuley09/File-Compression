#include <drogon/drogon.h>
#include "helpers.hpp"
#include "huffman.hpp"
#include <sstream>

/**
 * x64 Native Tools Comand Prompt for VS 2022
 * --------------------------------------------------------------------------
 * 1. cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/vcpkg/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-windows
 * 2. cmake --build build --config Release
 * 3. .\build\Release\hello.exe
 */

/**
 * Mechanics:
 * CMake generates a build system (MSVC, Ninja, Makefiles).
 * The build system calls the compiler with the merged include/link directives coming from Drogon::Drogon.
 * You get a static binding between your target and Drogon’s libraries with no manual path setup.
 */


int main() {
    std::string filepath = "WebFiles/sample.html";
    std::string content = parseHtmlFile(filepath);

    auto& app = drogon::app();

    app.registerHandler(
            "/",
            [content](const drogon::HttpRequestPtr&,
                      std::function<void(const drogon::HttpResponsePtr&)>&& cb)
            {
                auto resp = drogon::HttpResponse::newHttpResponse();
                resp->setContentTypeCode(drogon::CT_TEXT_HTML);
                resp->setBody(content);
                cb(resp);
            }
        )
        .registerHandler(
            "/user/{user-name}",
            [](const drogon::HttpRequestPtr&,
               std::function<void(const drogon::HttpResponsePtr&)>&& cb,
               const std::string& name)
            {
                auto resp = drogon::HttpResponse::newHttpResponse();
                resp->setBody("Hello, " + name + "!");
                cb(resp);
            },
            {drogon::Get}
        )
        .registerHandler(
            "/hello",
            [](const drogon::HttpRequestPtr& req,
                std::function<void(const drogon::HttpResponsePtr&)>&& cb)
            {
                std::string name = req->getParameter("user");
                auto resp = drogon::HttpResponse::newHttpResponse();
                resp->setBody("Hello hello, " + name + "!");
                cb(resp);
            },
            {drogon::Get}

        )
        .registerHandler(
            "/upload-file-huf",
            [](const drogon::HttpRequestPtr& req,
                std::function<void(const drogon::HttpResponsePtr&)>&& cb)
            {
                drogon::MultiPartParser fileUpload;
                if(fileUpload.parse(req) != 0  || fileUpload.getFiles().size() != 1) {
                    auto resp = drogon::HttpResponse::newHttpResponse();
                    resp->setBody("One file at a time!");
                    resp->setStatusCode(drogon::k403Forbidden);
                    cb(resp);
                    return;
                }

                auto& uploaded = fileUpload.getFiles()[0];
                auto md5 = uploaded.getMd5();

                uploaded.save();

                std::string baseFilename = uploaded.getFileName();
                std::string encodedPath = "encoded/" + baseFilename + ".huf";
                std::string decodedPath = "outputs/decoded-" + baseFilename;

                int res = compress_file(baseFilename);
                if(res == 1) {
                    auto err = drogon::HttpResponse::newHttpResponse();
                    err->setBody("unable to perform compression");
                    err->setStatusCode(drogon::k403Forbidden);
                    cb(err);
                    return;
                }

                std::ifstream in(encodedPath); // encodedPath
                if(!in.good()) {
                    auto err = drogon::HttpResponse::newHttpResponse();
                    err->setBody("failed to open encoded file");
                    err->setStatusCode(drogon::k500InternalServerError);
                    cb(err);
                    return;
                }

                // auto resp = drogon::HttpResponse::newHttpResponse();
                // resp->setBody("the server has calculated the files md5 hash value to be " + md5);
                // std::string attachment = "attachment; filename=" + encodedPath;
                // resp->addHeader("Content-Disposition", attachment);

                // auto resp = drogon::HttpResponse::newFileResponse(
                //     decodedPath,                          // path to file
                //     "decoded-" + baseFilename,                // filename sent to user
                //     drogon::CT_APPLICATION_OCTET_STREAM   // correct MIME type ... idk but it should it should work ig
                // );
                
                auto resp = drogon::HttpResponse::newFileResponse(
                    encodedPath,                          // path to file
                    baseFilename + ".huf",                // filename sent to user
                    drogon::CT_APPLICATION_OCTET_STREAM   // correct MIME type ... idk but it should it should work ig
                );
                
                // resp->addHeader(
                //     "Content-Disposition",
                //     "attachment; filename=\"decoded-" + baseFilename + "\""
                // );

                resp->addHeader(
                    "Content-Disposition",
                    "attachment; filename=\"" + baseFilename + ".huf\""
                );

                // the 
                cb(resp);
            },
            {drogon::Post}
        )
        .registerHandler(
            "/upload-file-decoded",
            [](const drogon::HttpRequestPtr& req,
                std::function<void(const drogon::HttpResponsePtr&)>&& cb)
            {
                drogon::MultiPartParser fileUpload;
                if(fileUpload.parse(req) != 0  || fileUpload.getFiles().size() != 1) {
                    auto resp = drogon::HttpResponse::newHttpResponse();
                    resp->setBody("One file at a time!");
                    resp->setStatusCode(drogon::k403Forbidden);
                    cb(resp);
                    return;
                }

                auto& uploaded = fileUpload.getFiles()[0];
                auto md5 = uploaded.getMd5();

                uploaded.save();

                std::string baseFilename = uploaded.getFileName();
                std::string encodedPath = "encoded/" + baseFilename + ".huf";
                std::string decodedPath = "outputs/decoded-" + baseFilename;

                int res = compress_file(baseFilename);
                if(res == 1) {
                    auto err = drogon::HttpResponse::newHttpResponse();
                    err->setBody("unable to perform compression");
                    err->setStatusCode(drogon::k403Forbidden);
                    cb(err);
                    return;
                }

                std::ifstream in(encodedPath); // encodedPath
                if(!in.good()) {
                    auto err = drogon::HttpResponse::newHttpResponse();
                    err->setBody("failed to open encoded file");
                    err->setStatusCode(drogon::k500InternalServerError);
                    cb(err);
                    return;
                }

                // auto resp = drogon::HttpResponse::newHttpResponse();
                // resp->setBody("the server has calculated the files md5 hash value to be " + md5);
                // std::string attachment = "attachment; filename=" + encodedPath;
                // resp->addHeader("Content-Disposition", attachment);

                auto resp = drogon::HttpResponse::newFileResponse(
                    decodedPath,                          // path to file
                    "decoded-" + baseFilename,                // filename sent to user
                    drogon::CT_APPLICATION_OCTET_STREAM   // correct MIME type ... idk but it should it should work ig
                );
                
                // auto resp = drogon::HttpResponse::newFileResponse(
                //     encodedPath,                          // path to file
                //     baseFilename + ".huf",                // filename sent to user
                //     drogon::CT_APPLICATION_OCTET_STREAM   // correct MIME type ... idk but it should it should work ig
                // );
                
                resp->addHeader(
                    "Content-Disposition",
                    "attachment; filename=\"decoded-" + baseFilename + "\""
                );

                // resp->addHeader(
                //     "Content-Disposition",
                //     "attachment; filename=\"" + baseFilename + ".huf\""
                // );

                // the 
                cb(resp);
            },
            {drogon::Post}
        )
        .setClientMaxBodySize(20 * 2000 * 2000)
        .setUploadPath("./uploads")
        .addListener("127.0.0.1", 8848);
    
        app.run();
}