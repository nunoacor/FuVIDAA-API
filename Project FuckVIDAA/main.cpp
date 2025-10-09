#define CPPHTTPLIB_OPENSSL_SUPPORT

#include <stdio.h>
#include <iostream>
#include "httplib.h"
#include "json.hpp"


int main()
{
    httplib::SSLServer http("/root/category-ui.vidaahub.com.crt",
                            "/root/category-ui.vidaahub.com.key");

    http.Options(R"(/.*)", [](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "POST, GET, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
        res.set_content("", "text/plain");
        });

    httplib::Client external("https://category-ui.vidaahub.com");
    http.set_error_handler([&external](const httplib::Request& req, httplib::Response& res) {
        if (res.status == 404) {
            // Forward the full request path + query string
            std::string target = req.target; // includes both path and query string
            auto ext_res = external.Get(target.c_str());

            if (ext_res) {
                // Forward the external response
                res.status = ext_res->status;
                res.set_content(ext_res->body, ext_res->get_header_value("Content-Type").c_str());
            }
            else {
                // If the external server is unreachable
                res.status = 502;
                res.set_content("Bad Gateway: external server not reachable", "text/plain");
            }
        }
        });
    http.Get("/api/v1.0.0/categoryApi/categoryFirstResult", [](const httplib::Request& req, httplib::Response& res) {
        nlohmann::json j = R"({
        "categoryInfo": {
            "title": "appstore webpage",
            "bgPic": "",
            "picRatioStyle": "1:1",
            "shapeStyle": 0,
            "searchCategorys": [
                {"index":1,"typeCode":"8028","searchCategoryId":"8028706","searchCategoryType":0,"title":"Movies & TV series"},
                {"index":2,"typeCode":"8028","searchCategoryId":"8028707","searchCategoryType":0,"title":"News & Weather"},
                {"index":3,"typeCode":"8028","searchCategoryId":"8028742","searchCategoryType":0,"title":"Entertainment"},
                {"index":4,"typeCode":"8028","searchCategoryId":"8028708","searchCategoryType":0,"title":"Nature & Travel"},
                {"index":5,"typeCode":"8028","searchCategoryId":"8028709","searchCategoryType":0,"title":"Kids"},
                {"index":6,"typeCode":"8028","searchCategoryId":"8028710","searchCategoryType":0,"title":"Music"},
                {"index":7,"typeCode":"8028","searchCategoryId":"8028711","searchCategoryType":0,"title":"Sports"},
                {"index":8,"typeCode":"8028","searchCategoryId":"8028712","searchCategoryType":0,"title":"Games"},
                {"index":9,"typeCode":"8028","searchCategoryId":"8028713","searchCategoryType":0,"title":"Social"}
            ],
            "multiTitle": {"eng":"appstore webpage"},
            "searchResult": {
                "searchWords":"",
                "voiceTip":"",
                "searchCategoryId":"8028706",
                "nextPage":2,
                "columns":[
                    {
                        "tiles":[
                            {
                                "index":0,
                                "id":2446,
                                "original":2,
                                "productCode":"600",
                                "typeCode":"600002",
                                "logInfo":{"objectid":"2446","objecttype":"600002","curpageid":"8028706","curpagetype":"8028","parentid":"1000001","parenttype":"8026","original":"2","algid":"-1"},
                                "showInfo":{"frontPic":"https://img.vidaahub.com/s3_bucket/9999/app/9999_2433186e-c04c-4f86-a4b3-6c7ce5d62c04/b7a1158cac4bbe11f7df7115eab0ffd3?f=webp&resize=w_300,h_300","title":"Unico Play: Movies and Series","slogan":"","width":300,"height":300,"provider":9999,"providerIcon":"https://img.vidaahub.com/epgdata/mamPic/600/114/202010201004276346.png","promotionalPic":"https://img.vidaahub.com/vidaa/2025/3/202503130158043806.jpg","shortDesc":"","appIcon":""},
                                "appInfo":{"type":0,"deletable":0,"movable":1,"url":"https://smarttv.unicoplay.com/hisense/","openMode":"99","icon":"https://img.vidaahub.com/vidaa/2025/3/202503130212468798.jpg","unifiedAppName":"2446","configUrl":"","configUrlDownload":0,"hasDetailPage":1,"packaged":0,"subCategory":"Movies & TV series","categoryName":"Películas y series de TV ","fee":1,"rating":"0","parentControlRating":3,"appBundle":"","multiviewType":0,"unsearchable":0},
                                "directPlayInfo":{"playParamList":[]},
                                "appContentId":0,
                                "appHasDetailPage":0
                            }
                        ],
                        "totalCount":244
                    }
                ]
            }
        },
        "resultCode":0,
        "signatureServer":"idkwhatthisisfor"
    })"_json;

		res.set_content(j.dump(), "application/json");
        });

    std::cout << "Server listening on port 8080..." << std::endl;
    http.listen("0.0.0.0", 8080);

    return 0;
}
