#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>

int main(void) {
    const char *key = getenv("APCA_API_KEY_ID");
    const char *secret = getenv("APCA_API_SECRET_KEY");
    if (!key || !secret) {
        fprintf(stderr, "Set APCA_API_KEY_ID and APCA_API_SECRET_KEY\n");
        return 1;
    }

    curl_global_init(CURL_GLOBAL_DEFAULT);
    CURL *curl = curl_easy_init();
    if (!curl) return 1;

    char h1[256], h2[256];
    snprintf(h1, sizeof h1, "APCA-API-KEY-ID: %s", key);
    snprintf(h2, sizeof h2, "APCA-API-SECRET-KEY: %s", secret);
    struct curl_slist *headers = curl_slist_append(NULL, h1);
    headers = curl_slist_append(headers, h2);

    curl_easy_setopt(curl, CURLOPT_URL,
        "https://data.alpaca.markets/v2/stocks/AAPL/trades/latest?feed=sip");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    /* libcurl prints the response body to stdout by default */
    CURLcode res = curl_easy_perform(curl);
    long status = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);

    if (res != CURLE_OK)
        fprintf(stderr, "\ncurl: %s\n", curl_easy_strerror(res));
    else
        printf("\nHTTP %ld\n", status);

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return (res == CURLE_OK && status == 200) ? 0 : 1;
}
