// Android monetization example for TRG.
// Uses Google's official test ad unit IDs. Never click your own live ads.
// Replace the sample AdMob application ID in AndroidManifest.xml before release.
// Create matching products in Play Console before testing purchases.

add (monetization)

ads provider admob
ads initialize

// Banner test ad.
ads banner "ca-app-pub-3940256099942544/9214589741"

// Full-screen test ad. Result is "shown" or an error string.
word interstitial_result = ""
ads interstitial "ca-app-pub-3940256099942544/1033173712" interstitial_result
say "Interstitial:" interstitial_result

// Rewarded test ad. Result is "earned", "not_earned", or an error string.
word reward_result = ""
ads rewarded "ca-app-pub-3940256099942544/5224354917" reward_result
say "Reward:" reward_result

// Google Play Billing: use a product ID created for this app.
// Product type is inapp for a one-time item, or subs for a subscription.
purchase initialize
word product_info = ""
purchase details "trg_premium" inapp product_info
say product_info

word purchase_result = ""
purchase buy "trg_premium" inapp purchase_result
say "Purchase state:" purchase_result

// A purchase is NOT an entitlement until a secure server verifies its token.
// Fetch the token only to send it to your own HTTPS verification backend.
word purchase_token = ""
purchase token "trg_premium" purchase_token

// Only after your backend confirms the purchase:
// purchase acknowledge "trg_premium" ack_result
// For a verified consumable product, use purchase consume instead.

// Restore products currently owned by this Play account.
word owned_products = ""
purchase restore owned_products
say "Owned products:" owned_products

// Add this command to a privacy/settings button when users need to reopen consent options.
// ads privacy

// Remove the banner when it is no longer needed.
ads hide
