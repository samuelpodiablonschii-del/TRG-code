package com.trg.studio;

import android.app.Activity;
import android.net.Uri;
import android.view.Gravity;
import android.view.ViewGroup;
import android.widget.FrameLayout;

import com.android.billingclient.api.AcknowledgePurchaseParams;
import com.android.billingclient.api.BillingClient;
import com.android.billingclient.api.BillingFlowParams;
import com.android.billingclient.api.BillingResult;
import com.android.billingclient.api.ConsumeParams;
import com.android.billingclient.api.PendingPurchasesParams;
import com.android.billingclient.api.ProductDetails;
import com.android.billingclient.api.Purchase;
import com.android.billingclient.api.PurchasesUpdatedListener;
import com.android.billingclient.api.QueryProductDetailsParams;
import com.android.billingclient.api.QueryPurchasesParams;
import com.android.billingclient.api.QueryProductDetailsResult;
import com.android.billingclient.api.ProductDetailsResponseListener;
import com.android.billingclient.api.PurchasesResponseListener;

import com.google.android.gms.ads.AdError;
import com.google.android.gms.ads.AdListener;
import com.google.android.gms.ads.AdRequest;
import com.google.android.gms.ads.AdSize;
import com.google.android.gms.ads.AdView;
import com.google.android.gms.ads.FullScreenContentCallback;
import com.google.android.gms.ads.LoadAdError;
import com.google.android.gms.ads.MobileAds;
import com.google.android.gms.ads.interstitial.InterstitialAd;
import com.google.android.gms.ads.interstitial.InterstitialAdLoadCallback;
import com.google.android.gms.ads.rewarded.RewardedAd;
import com.google.android.gms.ads.rewarded.RewardedAdLoadCallback;
import com.google.android.ump.ConsentInformation;
import com.google.android.ump.ConsentRequestParameters;
import com.google.android.ump.UserMessagingPlatform;

import java.util.ArrayList;
import java.util.Collections;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.TimeUnit;
import java.util.concurrent.atomic.AtomicReference;
import java.util.concurrent.ConcurrentHashMap;

/**
 * Android monetisation bridge used by the TRG interpreter.
 *
 * Ad networks implement AdProvider and register under a provider name. AdMob
 * is the built-in adapter; mediation adapters can be added as Gradle
 * dependencies without changing TRG source programs.
 */
public final class TrgMonetization {
    public interface Result {
        void complete(String value);
    }

    public interface AdProvider {
        void initialize(Activity activity, Result result);
        void showBanner(Activity activity, String unitId, Result result);
        void hideBanner();
        void showInterstitial(Activity activity, String unitId, Result result);
        void showRewarded(Activity activity, String unitId, Result result);
        default void onResume() { }
        default void onPause() { }
        void destroy();
    }

    private final Activity activity;
    private final Map<String, AdProvider> providers = new HashMap<>();
    private String selectedProvider = "admob";
    private AdProvider activeProvider;
    private BillingClient billing;
    private volatile boolean billingReady;
    private final Map<String, Purchase> purchasesByProduct = new ConcurrentHashMap<>();
    private volatile CountDownLatch purchaseLatch;
    private volatile String purchaseCallbackResult = "idle";

    public TrgMonetization(Activity activity) {
        this.activity = activity;
        registerProvider("admob", new AdMobProvider());
        activeProvider = providers.get(selectedProvider);
    }

    /** Register a provider adapter supplied by an app or a mediation plugin. */
    public synchronized void registerProvider(String name, AdProvider provider) {
        if (name == null || name.trim().isEmpty() || provider == null)
            throw new IllegalArgumentException("Provider name and adapter are required");
        providers.put(name.trim().toLowerCase(), provider);
    }

    public String execute(String request) {
        if (request == null) return "error:empty_request";
        String[] parts = request.split("\\|", -1);
        if (parts.length < 2 || !"monetize".equals(parts[0])) return "error:invalid_request";
        String action = parts[1];
        String first = parts.length > 2 ? Uri.decode(parts[2]) : "";
        String second = parts.length > 3 ? Uri.decode(parts[3]) : "";
        try {
            switch (action) {
                case "ads_provider":
                    return selectProvider(first);
                case "ads_init":
                    return initializeAds();
                case "ads_banner":
                    return awaitResult(done -> requireProvider().showBanner(activity, first, done));
                case "ads_hide":
                    return awaitResult(done -> { requireProvider().hideBanner(); done.complete("hidden"); });
                case "ads_privacy":
                    return awaitResult(done -> UserMessagingPlatform.showPrivacyOptionsForm(activity,
                            error -> done.complete(error == null ? "closed" : "error:privacy:" + error.getMessage())));
                case "ads_interstitial":
                    return awaitResult(done -> requireProvider().showInterstitial(activity, first, done));
                case "ads_rewarded":
                    return awaitResult(done -> requireProvider().showRewarded(activity, first, done));
                case "purchase_init":
                    if (!ensureBilling()) return "error:billing_unavailable";
                    restorePurchases();
                    return "ready";
                case "purchase_details":
                    return productDetails(first, second);
                case "purchase_buy":
                    return buy(first, second);
                case "purchase_restore":
                    return restorePurchases();
                case "purchase_token": {
                    Purchase purchase = purchasesByProduct.get(first);
                    return purchase == null ? "" : purchase.getPurchaseToken();
                }
                case "purchase_state":
                    return purchaseState(first);
                case "purchase_ack":
                    return acknowledge(first);
                case "purchase_consume":
                    return consume(first);
                default:
                    return "error:unknown_monetization_action";
            }
        } catch (Exception exception) {
            return "error:" + safeMessage(exception);
        }
    }

    private String selectProvider(String name) {
        String key = name == null ? "" : name.trim().toLowerCase();
        return awaitResult(done -> {
            synchronized (this) {
                AdProvider provider = providers.get(key);
                if (provider == null) {
                    done.complete("error:provider_not_registered:" + key);
                    return;
                }
                if (activeProvider != null && activeProvider != provider) activeProvider.hideBanner();
                selectedProvider = key;
                activeProvider = provider;
            }
            done.complete("provider:" + key);
        });
    }

    private synchronized AdProvider requireProvider() {
        if (activeProvider == null) throw new IllegalStateException("No ad provider is registered");
        return activeProvider;
    }

    private String initializeAds() {
        return awaitResult(done -> {
            ConsentInformation consent = UserMessagingPlatform.getConsentInformation(activity);
            ConsentRequestParameters parameters = new ConsentRequestParameters.Builder()
                    .setTagForUnderAgeOfConsent(true)
                    .build();
            consent.requestConsentInfoUpdate(activity, parameters,
                    () -> UserMessagingPlatform.loadAndShowConsentFormIfRequired(activity, formError -> {
                        if (formError != null) {
                            done.complete("error:consent:" + formError.getMessage());
                            return;
                        }
                        if (!consent.canRequestAds()) {
                            done.complete("consent_required");
                            return;
                        }
                        requireProvider().initialize(activity, done);
                    }),
                    error -> done.complete("error:consent_update:" + error.getMessage()));
        });
    }

    private String awaitResult(java.util.function.Consumer<Result> operation) {
        if (android.os.Looper.myLooper() == android.os.Looper.getMainLooper())
            return "error:cannot_wait_on_ui_thread";
        CountDownLatch latch = new CountDownLatch(1);
        AtomicReference<String> result = new AtomicReference<>("error:timeout");
        Result callback = value -> {
            result.set(value == null ? "error:empty_result" : value);
            latch.countDown();
        };
        activity.runOnUiThread(() -> {
            try { operation.accept(callback); }
            catch (Exception exception) { callback.complete("error:" + safeMessage(exception)); }
        });
        try {
            if (!latch.await(90, TimeUnit.SECONDS)) return "error:timeout";
        } catch (InterruptedException exception) {
            Thread.currentThread().interrupt();
            return "error:interrupted";
        }
        return result.get();
    }

    private boolean ensureBilling() {
        if (billingReady && billing != null && billing.isReady()) return true;
        CountDownLatch latch = new CountDownLatch(1);
        AtomicReference<Boolean> ready = new AtomicReference<>(false);
        synchronized (this) {
            if (billing == null) {
                PurchasesUpdatedListener listener = (result, purchases) -> {
                    if (result.getResponseCode() == BillingClient.BillingResponseCode.OK && purchases != null) {
                        boolean completed = false;
                        boolean pending = false;
                        for (Purchase purchase : purchases) {
                            rememberPurchase(purchase);
                            if (purchase.getPurchaseState() == Purchase.PurchaseState.PURCHASED) completed = true;
                            else if (purchase.getPurchaseState() == Purchase.PurchaseState.PENDING) pending = true;
                        }
                        purchaseCallbackResult = completed ? "purchased_unverified" : pending ? "pending" : "error:no_purchase";
                    } else if (result.getResponseCode() == BillingClient.BillingResponseCode.USER_CANCELED) {
                        purchaseCallbackResult = "cancelled";
                    } else {
                        purchaseCallbackResult = "error:billing:" + result.getDebugMessage();
                    }
                    CountDownLatch waiting = purchaseLatch;
                    if (waiting != null) waiting.countDown();
                };
                billing = BillingClient.newBuilder(activity)
                        .setListener(listener)
                        .enablePendingPurchases(PendingPurchasesParams.newBuilder()
                                .enableOneTimeProducts().enablePrepaidPlans().build())
                        .enableAutoServiceReconnection()
                        .build();
            }
        }
        if (billing.isReady()) return true;
        billing.startConnection(new com.android.billingclient.api.BillingClientStateListener() {
            @Override public void onBillingSetupFinished(BillingResult result) {
                boolean ok = result.getResponseCode() == BillingClient.BillingResponseCode.OK;
                billingReady = ok;
                ready.set(ok);
                latch.countDown();
            }
            @Override public void onBillingServiceDisconnected() { billingReady = false; }
        });
        try { return latch.await(20, TimeUnit.SECONDS) && ready.get(); }
        catch (InterruptedException exception) {
            Thread.currentThread().interrupt();
            return false;
        }
    }

    private String productDetails(String productId, String type) {
        if (!ensureBilling()) return "error:billing_unavailable";
        AtomicReference<String> result = new AtomicReference<>("error:product_not_found");
        CountDownLatch latch = new CountDownLatch(1);
        queryProduct(productId, type, (billingResult, details) -> {
            if (billingResult.getResponseCode() == BillingClient.BillingResponseCode.OK && details != null) {
                String price = "";
                if (BillingClient.ProductType.SUBS.equals(type)) {
                    List<ProductDetails.SubscriptionOfferDetails> offers = details.getSubscriptionOfferDetails();
                    if (offers != null && !offers.isEmpty()) {
                        List<ProductDetails.PricingPhase> phases =
                                offers.get(0).getPricingPhases().getPricingPhaseList();
                        if (!phases.isEmpty()) price = phases.get(phases.size() - 1).getFormattedPrice();
                    }
                } else {
                    List<ProductDetails.OneTimePurchaseOfferDetails> offers =
                            details.getOneTimePurchaseOfferDetailsList();
                    if (offers != null && !offers.isEmpty()) price = offers.get(0).getFormattedPrice();
                    else if (details.getOneTimePurchaseOfferDetails() != null)
                        price = details.getOneTimePurchaseOfferDetails().getFormattedPrice();
                }
                result.set(details.getName() + " | " + details.getDescription() + " | " + price);
            } else result.set("error:" + billingResult.getDebugMessage());
            latch.countDown();
        });
        return awaitLatch(latch, result);
    }

    private String buy(String productId, String type) {
        if (!ensureBilling()) return "error:billing_unavailable";
        AtomicReference<ProductDetails> detailsRef = new AtomicReference<>();
        AtomicReference<String> queryError = new AtomicReference<>("error:product_not_found");
        CountDownLatch productLatch = new CountDownLatch(1);
        queryProduct(productId, type, (result, details) -> {
            if (result.getResponseCode() == BillingClient.BillingResponseCode.OK && details != null)
                detailsRef.set(details);
            else queryError.set("error:" + result.getDebugMessage());
            productLatch.countDown();
        });
        if (!awaitLatchBoolean(productLatch)) return queryError.get();
        ProductDetails details = detailsRef.get();
        if (details == null) return queryError.get();

        String offerToken = "";
        if (BillingClient.ProductType.SUBS.equals(type)) {
            List<ProductDetails.SubscriptionOfferDetails> offers = details.getSubscriptionOfferDetails();
            if (offers == null || offers.isEmpty()) return "error:no_eligible_subscription_offer";
            offerToken = offers.get(0).getOfferToken();
        } else {
            List<ProductDetails.OneTimePurchaseOfferDetails> offers =
                    details.getOneTimePurchaseOfferDetailsList();
            if (offers != null && !offers.isEmpty()) offerToken = offers.get(0).getOfferToken();
            else if (details.getOneTimePurchaseOfferDetails() != null)
                offerToken = details.getOneTimePurchaseOfferDetails().getOfferToken();
        }

        BillingFlowParams.ProductDetailsParams.Builder productParams =
                BillingFlowParams.ProductDetailsParams.newBuilder().setProductDetails(details);
        if (!offerToken.isEmpty()) productParams.setOfferToken(offerToken);
        BillingFlowParams flow = BillingFlowParams.newBuilder()
                .setProductDetailsParamsList(Collections.singletonList(productParams.build()))
                .build();

        purchaseCallbackResult = "waiting";
        CountDownLatch purchaseDone = new CountDownLatch(1);
        purchaseLatch = purchaseDone;
        activity.runOnUiThread(() -> {
            BillingResult launch = billing.launchBillingFlow(activity, flow);
            if (launch.getResponseCode() != BillingClient.BillingResponseCode.OK) {
                purchaseCallbackResult = "error:" + launch.getDebugMessage();
                purchaseDone.countDown();
            }
        });
        if (!awaitPurchaseCompletion(purchaseDone)) {
            purchaseLatch = null;
            return "error:purchase_timeout";
        }
        purchaseLatch = null;
        return purchaseCallbackResult;
    }

    private interface ProductCallback {
        void complete(BillingResult result, ProductDetails details);
    }

    private void queryProduct(String productId, String type, ProductCallback callback) {
        if (!BillingClient.ProductType.INAPP.equals(type) && !BillingClient.ProductType.SUBS.equals(type)) {
            callback.complete(BillingResult.newBuilder()
                    .setResponseCode(BillingClient.BillingResponseCode.DEVELOPER_ERROR)
                    .setDebugMessage("Product type must be inapp or subs").build(), null);
            return;
        }
        QueryProductDetailsParams.Product product = QueryProductDetailsParams.Product.newBuilder()
                .setProductId(productId).setProductType(type).build();
        QueryProductDetailsParams params = QueryProductDetailsParams.newBuilder()
                .setProductList(Collections.singletonList(product)).build();
        billing.queryProductDetailsAsync(params, (result, queryResult) -> {
            ProductDetails found = null;
            if (queryResult != null) {
                for (ProductDetails candidate : queryResult.getProductDetailsList()) {
                    if (productId.equals(candidate.getProductId())) { found = candidate; break; }
                }
            }
            callback.complete(result, found);
        });
    }

    private String restorePurchases() {
        if (!ensureBilling()) return "error:billing_unavailable";
        List<String> owned = Collections.synchronizedList(new ArrayList<>());
        CountDownLatch inappLatch = new CountDownLatch(1);
        CountDownLatch subsLatch = new CountDownLatch(1);
        queryOwned(BillingClient.ProductType.INAPP, owned, inappLatch);
        queryOwned(BillingClient.ProductType.SUBS, owned, subsLatch);
        if (!awaitLatchBoolean(inappLatch) || !awaitLatchBoolean(subsLatch)) return "error:restore_timeout";
        for (String item : owned) if (item.startsWith("!error:")) return item.substring(1);
        if (owned.isEmpty()) return "none";
        return android.text.TextUtils.join(",", owned);
    }

    private void queryOwned(String type, List<String> output, CountDownLatch latch) {
        QueryPurchasesParams params = QueryPurchasesParams.newBuilder().setProductType(type).build();
        billing.queryPurchasesAsync(params, (result, purchases) -> {
            if (result.getResponseCode() == BillingClient.BillingResponseCode.OK && purchases != null) {
                for (Purchase purchase : purchases) {
                    rememberPurchase(purchase);
                    String state = purchase.getPurchaseState() == Purchase.PurchaseState.PURCHASED
                            ? "purchased_unverified" : "pending";
                    for (String product : purchase.getProducts()) output.add(product + ":" + state);
                }
            } else {
                output.add("!error:" + result.getDebugMessage());
            }
            latch.countDown();
        });
    }

    private String purchaseState(String productId) {
        if (!ensureBilling()) return "error:billing_unavailable";
        List<String> owned = Collections.synchronizedList(new ArrayList<>());
        CountDownLatch a = new CountDownLatch(1), b = new CountDownLatch(1);
        queryOwned(BillingClient.ProductType.INAPP, owned, a);
        queryOwned(BillingClient.ProductType.SUBS, owned, b);
        if (!awaitLatchBoolean(a) || !awaitLatchBoolean(b)) return "error:query_timeout";
        for (String item : owned) if (item.startsWith("!error:")) return item.substring(1);
        for (String item : owned) if (item.startsWith(productId + ":")) return item.substring(productId.length() + 1);
        return "not_owned";
    }

    private synchronized void rememberPurchase(Purchase purchase) {
        if (purchase == null || purchase.getProducts().isEmpty()) return;
        for (String productId : purchase.getProducts()) purchasesByProduct.put(productId, purchase);
    }

    private String acknowledge(String productId) {
        if (!ensureBilling()) return "error:billing_unavailable";
        Purchase purchase = purchasesByProduct.get(productId);
        if (purchase == null) return "error:no_purchase_token";
        if (purchase.getPurchaseState() != Purchase.PurchaseState.PURCHASED) return "error:purchase_not_completed";
        if (purchase.isAcknowledged()) return "already_acknowledged";
        CountDownLatch latch = new CountDownLatch(1);
        AtomicReference<String> result = new AtomicReference<>("error:ack_timeout");
        AcknowledgePurchaseParams params = AcknowledgePurchaseParams.newBuilder()
                .setPurchaseToken(purchase.getPurchaseToken()).build();
        billing.acknowledgePurchase(params, billingResult -> {
            result.set(billingResult.getResponseCode() == BillingClient.BillingResponseCode.OK
                    ? "acknowledged" : "error:" + billingResult.getDebugMessage());
            latch.countDown();
        });
        return awaitLatch(latch, result);
    }

    private String consume(String productId) {
        if (!ensureBilling()) return "error:billing_unavailable";
        Purchase purchase = purchasesByProduct.get(productId);
        if (purchase == null) return "error:no_purchase_token";
        if (purchase.getPurchaseState() != Purchase.PurchaseState.PURCHASED) return "error:purchase_not_completed";
        CountDownLatch latch = new CountDownLatch(1);
        AtomicReference<String> result = new AtomicReference<>("error:consume_timeout");
        ConsumeParams params = ConsumeParams.newBuilder().setPurchaseToken(purchase.getPurchaseToken()).build();
        billing.consumeAsync(params, (billingResult, token) -> {
            result.set(billingResult.getResponseCode() == BillingClient.BillingResponseCode.OK
                    ? "consumed" : "error:" + billingResult.getDebugMessage());
            latch.countDown();
        });
        return awaitLatch(latch, result);
    }

    private static String awaitLatch(CountDownLatch latch, AtomicReference<String> result) {
        return awaitLatchBoolean(latch) ? result.get() : "error:timeout";
    }

    private static boolean awaitLatchBoolean(CountDownLatch latch) {
        try { return latch.await(30, TimeUnit.SECONDS); }
        catch (InterruptedException exception) {
            Thread.currentThread().interrupt();
            return false;
        }
    }

    private static boolean awaitPurchaseCompletion(CountDownLatch latch) {
        try { return latch.await(5, TimeUnit.MINUTES); }
        catch (InterruptedException exception) {
            Thread.currentThread().interrupt();
            return false;
        }
    }

    private static String safeMessage(Exception exception) {
        String message = exception.getMessage();
        return message == null ? exception.getClass().getSimpleName()
                : message.replace('|', '/').replace('\n', ' ');
    }

    public void onResume() {
        AdProvider provider = activeProvider;
        if (provider != null) provider.onResume();
    }

    public void onPause() {
        AdProvider provider = activeProvider;
        if (provider != null) provider.onPause();
    }

    public synchronized void close() {
        if (activeProvider != null) activeProvider.destroy();
        if (billing != null) {
            billing.endConnection();
            billing = null;
            billingReady = false;
        }
    }

    private static final class AdMobProvider implements AdProvider {
        private AdView banner;

        @Override public void initialize(Activity activity, Result result) {
            com.google.android.gms.ads.RequestConfiguration safeAudience =
                    new com.google.android.gms.ads.RequestConfiguration.Builder()
                            .setTagForUnderAgeOfConsent(
                                    com.google.android.gms.ads.RequestConfiguration.TAG_FOR_UNDER_AGE_OF_CONSENT_TRUE)
                            .setMaxAdContentRating(
                                    com.google.android.gms.ads.RequestConfiguration.MAX_AD_CONTENT_RATING_G)
                            .build();
            MobileAds.setRequestConfiguration(safeAudience);
            MobileAds.initialize(activity, status -> result.complete("ready"));
        }

        @Override public void showBanner(Activity activity, String unitId, Result result) {
            if (unitId == null || unitId.trim().isEmpty()) {
                result.complete("error:missing_ad_unit_id");
                return;
            }
            hideBanner();
            banner = new AdView(activity);
            banner.setAdUnitId(unitId);
            banner.setAdSize(AdSize.BANNER);
            banner.setAdListener(new AdListener() {
                @Override public void onAdLoaded() { result.complete("loaded"); }
                @Override public void onAdFailedToLoad(LoadAdError error) {
                    result.complete("error:" + error.getMessage());
                }
            });
            ViewGroup content = activity.findViewById(android.R.id.content);
            if (content == null) {
                result.complete("error:no_content_view");
                return;
            }
            FrameLayout.LayoutParams layout = new FrameLayout.LayoutParams(
                    ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT,
                    Gravity.BOTTOM | Gravity.CENTER_HORIZONTAL);
            content.addView(banner, layout);
            banner.loadAd(new AdRequest.Builder().build());
        }

        @Override public void hideBanner() {
            if (banner != null) {
                ViewGroup parent = (ViewGroup) banner.getParent();
                if (parent != null) parent.removeView(banner);
                banner.destroy();
                banner = null;
            }
        }

        @Override public void showInterstitial(Activity activity, String unitId, Result result) {
            InterstitialAd.load(activity, unitId, new AdRequest.Builder().build(),
                    new InterstitialAdLoadCallback() {
                        @Override public void onAdLoaded(InterstitialAd ad) {
                            ad.setFullScreenContentCallback(new FullScreenContentCallback() {
                                @Override public void onAdDismissedFullScreenContent() { result.complete("shown"); }
                                @Override public void onAdFailedToShowFullScreenContent(AdError error) {
                                    result.complete("error:" + error.getMessage());
                                }
                            });
                            ad.show(activity);
                        }
                        @Override public void onAdFailedToLoad(LoadAdError error) {
                            result.complete("error:" + error.getMessage());
                        }
                    });
        }

        @Override public void showRewarded(Activity activity, String unitId, Result result) {
            RewardedAd.load(activity, unitId, new AdRequest.Builder().build(),
                    new RewardedAdLoadCallback() {
                        @Override public void onAdLoaded(RewardedAd ad) {
                            final boolean[] earned = {false};
                            ad.setFullScreenContentCallback(new FullScreenContentCallback() {
                                @Override public void onAdDismissedFullScreenContent() {
                                    result.complete(earned[0] ? "earned" : "not_earned");
                                }
                                @Override public void onAdFailedToShowFullScreenContent(AdError error) {
                                    result.complete("error:" + error.getMessage());
                                }
                            });
                            ad.show(activity, reward -> earned[0] = true);
                        }
                        @Override public void onAdFailedToLoad(LoadAdError error) {
                            result.complete("error:" + error.getMessage());
                        }
                    });
        }

        @Override public void onResume() { if (banner != null) banner.resume(); }
        @Override public void onPause() { if (banner != null) banner.pause(); }
        @Override public void destroy() { hideBanner(); }
    }
}
