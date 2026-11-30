/*
Svipe Desktop — Svipe additions to Telegram Desktop.
*/
#include "svipe/svipe_strings.h"

#include "lang/lang_instance.h"
#include "lang/lang_keys.h"

namespace Svipe {
namespace {

struct Translations {
	const char *en;
	const char *uz;
	const char *ru;
};

// Verbatim from the Android app's strings.xml files, so both apps say the same thing.
Translations Lookup(Str key) {
	switch (key) {
	case Str::MessageTypes: return {
		"Message types",
		"Xabar turlari",
		"Типы сообщений" };
	case Str::MessageTypesAll: return {
		"Message types in all chats",
		"Barcha suhbatlarda xabar turlari",
		"Типы сообщений во всех чатах" };
	case Str::MutedTypesHeader: return {
		"Muted message types",
		"Ovozsiz xabar turlari",
		"Типы сообщений без звука" };
	case Str::UnmutedTypesHeader: return {
		"Unmuted message types",
		"Ovozli xabar turlari",
		"Типы сообщений со звуком" };
	case Str::MutedTypesInfo: return {
		"These kinds never notify you, even when the chat itself is not muted.",
		"Bu turlar hech qachon bildirishnoma bermaydi — suhbatning o'zi ovozsiz qilinmagan bo'lsa ham.",
		"Эти типы никогда не уведомляют — даже если у чата звук включён." };
	case Str::UnmutedTypesInfo: return {
		"These kinds always notify you, even when the chat itself is muted.",
		"Bu turlar har doim bildirishnoma beradi — suhbatning o'zi ovozsiz qilingan bo'lsa ham.",
		"Эти типы уведомляют всегда — даже если у чата отключён звук." };
	case Str::TypeForwards: return {
		"Forwarded messages",
		"Yo'naltirilgan xabarlar",
		"Пересланные сообщения" };
	case Str::TypeLinks: return {
		"Messages with links",
		"Havolali xabarlar",
		"Сообщения со ссылками" };
	case Str::TypeMedia: return {
		"Photos and videos",
		"Rasm va videolar",
		"Фото и видео" };
	case Str::TypeVoice: return {
		"Voice and video messages",
		"Ovozli va video xabarlar",
		"Голосовые и видеосообщения" };
	case Str::TypeStickers: return {
		"Stickers and GIFs",
		"Stiker va GIFlar",
		"Стикеры и GIF" };
	case Str::TypeFiles: return {
		"Files and music",
		"Fayl va musiqa",
		"Файлы и музыка" };
	case Str::NotificationsBots: return {
		"Bots",
		"Botlar",
		"Боты" };
	case Str::NotificationsBotsMessages: return {
		"New Messages from Bots",
		"Botlardan yangi xabarlar",
		"Новые сообщения от ботов" };
	case Str::NotificationsBotsInfo: return {
		"Telegram counts bots as private chats, so silencing them means silencing your friends too. This silences only bots — new ones included.",
		"Telegram botlarni shaxsiy chat deb hisoblaydi, ya'ni ularni o'chirsangiz do'stlaringiz ham o'chadi. Bu esa faqat botlarni o'chiradi — yangilarini ham.",
		"Telegram считает ботов личными чатами, поэтому отключить их — значит отключить и друзей. Здесь отключаются только боты, включая новые." };
	case Str::NotificationsBotsExceptions: return {
		"Bots that still notify",
		"Bildirishnoma yuboradigan botlar",
		"Боты, которые уведомляют" };
	case Str::NotificationsBotsExceptionsInfo: return {
		"Bots added here keep notifying you while the rest stay silent.",
		"Bu yerga qo’shilgan botlar bildirishnoma berishda davom etadi, qolganlari esa jim turadi.",
		"Добавленные сюда боты продолжают уведомлять, остальные молчат." };
	case Str::NotificationsBotsOn: return {
		"On",
		"Yoqilgan",
		"Включены" };
	case Str::NotificationsBotsOff: return {
		"Muted",
		"O'chirilgan",
		"Отключены" };
	case Str::NotificationsBotOn: return {
		"Notifies",
		"Yuboradi",
		"Уведомляет" };
	case Str::NotificationsBotsOnlyBots: return {
		"Only bots can be added here.",
		"Bu yerga faqat botlarni qo’shish mumkin.",
		"Сюда можно добавлять только ботов." };
	case Str::MsgSyncTitle: return {
		"Deleted message sync",
		"O'chirilgan xabar sinxroni",
		"Синхронизация удалённых сообщений" };
	case Str::MsgSyncModeHeader: return {
		"Sync deleted & edited messages",
		"O'chirilgan va tahrirlangan xabarlarni sinxronlash",
		"Синхронизировать удалённые и изменённые сообщения" };
	case Str::MsgSyncWithPartner: return {
		"With the other person",
		"Suhbatdosh bilan",
		"С собеседником" };
	case Str::MsgSyncSelfOnly: return {
		"Only my own devices",
		"Faqat mening qurilmalarim",
		"Только мои устройства" };
	case Str::MsgSyncOff: return {
		"Don't sync",
		"Sinxronlanmasin",
		"Не синхронизировать" };
	case Str::MsgSyncModeInfo: return {
		"\"With the other person\" keeps a one-to-one chat's deleted and edited messages on all your devices and lets the other person see them too; you see theirs when they turn it on. \"Only my own devices\" keeps them on all your devices only. Never applies to groups, channels or Secret Chats.",
		"\"Suhbatdosh bilan\" — shaxsiy suhbatning o'chirilgan va tahrirlangan xabarlarini barcha qurilmalaringizda saqlaydi va suhbatdoshingizga ham ko'rsatadi; uning xabarlarini u ham yoqsa ko'rasiz. \"Faqat mening qurilmalarim\" — faqat barcha qurilmalaringizda saqlaydi. Guruh, kanal yoki Maxfiy chatlarga hech qachon qo'llanmaydi.",
		"«С собеседником» — хранит удалённые и изменённые сообщения личного чата на всех ваших устройствах и показывает их собеседнику; его сообщения вы увидите, когда включит он. «Только мои устройства» — хранит их только на всех ваших устройствах. Никогда не применяется к группам, каналам и секретным чатам." };
	case Str::MsgSyncOffConfirm: return {
		"If you turn sync off, the deleted and edited messages you have synced are removed from the server, your other devices stop receiving them and the other person can no longer see them. Turn it off?",
		"Sinxronni o'chirsangiz, siz sinxronlagan o'chirilgan va tahrirlangan xabarlar serverdan o'chiriladi, boshqa qurilmalaringizga kelmaydi va suhbatdoshingiz ularni ko'ra olmaydi. O'chirilsinmi?",
		"Если выключить синхронизацию, синхронизированные вами удалённые и изменённые сообщения будут удалены с сервера, перестанут приходить на другие ваши устройства и собеседник больше не сможет их видеть. Выключить?" };
	case Str::MsgSyncDelete: return {
		"Delete everything from the server",
		"Serverdan hammasini o'chirish",
		"Удалить всё с сервера" };
	case Str::MsgSyncDeleteInfo: return {
		"Removes every message you have synced. It stays on your device.",
		"Siz sinxronlagan barcha xabarni o'chiradi. Qurilmangizda qoladi.",
		"Удаляет все синхронизированные вами сообщения. На устройстве они останутся." };
	case Str::MsgSyncDeleteConfirm: return {
		"Delete every message you have synced to the server?",
		"Serverga sinxronlagan barcha xabaringiz o'chirilsinmi?",
		"Удалить все сообщения, синхронизированные вами на сервер?" };
	case Str::MsgSyncArchiveDeleted: return {
		"Synced messages deleted",
		"Sinxronlangan xabarlar o'chirildi",
		"Синхронизированные сообщения удалены" };
	case Str::MsgSyncFailed: return {
		"Couldn't reach the server. Try again.",
		"Serverga ulanib bo'lmadi. Qayta urinib ko'ring.",
		"Не удалось связаться с сервером. Попробуйте ещё раз." };
	case Str::MsgSyncPromptTitle: return {
		"Sync deleted & edited messages?",
		"O'chirilgan va tahrirlangan xabarlar sinxronlansinmi?",
		"Синхронизировать удалённые и изменённые сообщения?" };
	case Str::MsgSyncPromptMessage: return {
		"**Svipe** can keep the messages you delete or edit so you don't lose them. **Allow** — on all your devices and with the other person. **For me** — only on all your own devices. **Decline** — don't sync. You can change this any time in Settings.",
		"**Svipe** o'chirgan yoki tahrirlagan xabarlaringizni saqlab, yo'qotmasligingizga yordam beradi. **Ruxsat** — barcha qurilmalaringizda va suhbatdosh bilan. **O'zimga** — faqat o'z qurilmalaringizda. **Rad etish** — sinxronlamaslik. Istalgan payt Sozlamalarda o'zgartirasiz.",
		"**Svipe** может хранить сообщения, которые вы удаляете или редактируете, чтобы вы их не теряли. **Разрешить** — на всех ваших устройствах и с собеседником. **Мне** — только на ваших устройствах. **Отклонить** — не синхронизировать. Это можно изменить в Настройках." };
	case Str::MsgSyncSnackbar: return {
		"Sync deleted & edited messages?",
		"O'chirilgan va tahrirlangan xabarlar sinxronlansinmi?",
		"Синхронизировать удалённые и изменённые сообщения?" };
	case Str::MsgSyncAllow: return {
		"Allow",
		"Ruxsat",
		"Разрешить" };
	case Str::MsgSyncForMe: return {
		"For me",
		"O'zimga",
		"Мне" };
	case Str::MsgSyncDecline: return {
		"Decline",
		"Rad etish",
		"Отклонить" };
	case Str::MsgSyncGranted: return {
		"Sync on — you can change it in Settings",
		"Sinxron yoqildi — Sozlamalardan o'zgartirasiz",
		"Синхронизация включена — изменить можно в Настройках" };
	case Str::MsgSyncRemind: return {
		"Don't ask for a month",
		"Bir oy so'ralmasin",
		"Не спрашивать месяц" };
	case Str::MsgSyncRemindInfo: return {
		"Turn this on to stop all sync prompts for a month.",
		"Yoqsangiz, bir oygacha sinxronlash umuman so'ralmaydi.",
		"Включите, чтобы месяц не показывать запросы синхронизации." };
	case Str::MsgSyncNotSet: return {
		"Not set",
		"Tanlanmagan",
		"Не выбрано" };
	case Str::AvatarArchive: return {
		"Profile photo archive",
		"Profil rasmlari arxivi",
		"Архив фото профиля" };
	case Str::AvatarVisibilityHeader: return {
		"Who can see my archived photos",
		"Arxivdagi rasmlarimni kim ko'ra oladi",
		"Кто видит мои архивные фото" };
	case Str::AvatarVisibilityEveryone: return {
		"Everyone",
		"Hamma",
		"Все" };
	case Str::AvatarVisibilityContacts: return {
		"My contacts",
		"Kontaktlarim",
		"Мои контакты" };
	case Str::AvatarContactsConfirm: return {
		"To check who is in your contacts, Svipe stores your contacts' Telegram IDs on its own server. They are used only for this check — never passed to anyone else and never used for any other purpose — and are deleted as soon as you pick another option.",
		"Kim kontaktingiz ekanini tekshirish uchun Svipe kontaktlaringizning Telegram ID larini o'z serverida saqlaydi. Ular faqat shu tekshiruv uchun ishlatiladi — hech qachon uchinchi tomonga berilmaydi va boshqa hech qanday maqsadda ishlatilmaydi — hamda boshqa variantni tanlashingiz bilan o'chiriladi.",
		"Чтобы проверять, кто у вас в контактах, Svipe хранит Telegram ID ваших контактов на своём сервере. Они используются только для этой проверки — никогда не передаются третьим лицам и не используются ни для каких других целей — и удаляются, как только вы выберете другой вариант." };
	case Str::AvatarVisibilityNobody: return {
		"Nobody",
		"Hech kim",
		"Никто" };
	case Str::AvatarVisibilityOff: return {
		"Don't archive my photos",
		"Rasmlarimni arxivlamang",
		"Не архивировать мои фото" };
	case Str::AvatarVisibilityInfo: return {
		"Your archived photos are only ever shown to people Telegram already lets see your current profile photo. This setting can narrow that down, never widen it.",
		"Arxivdagi rasmlaringiz faqat Telegram allaqachon joriy profil rasmingizni ko'rishga ruxsat bergan odamlarga ko'rinadi. Bu sozlama uni faqat toraytiradi, hech qachon kengaytirmaydi.",
		"Архивные фото показываются только тем, кому Telegram и так разрешает видеть ваше текущее фото профиля. Эта настройка может только сузить круг, но не расширить его." };
	case Str::AvatarOptOutConfirm: return {
		"Your photos will no longer be archived, and everything already archived will be deleted.",
		"Rasmlaringiz endi arxivlanmaydi va arxivdagilari o'chiriladi.",
		"Ваши фото больше не будут архивироваться, а уже сохранённые будут удалены." };
	case Str::AvatarSyncHeader: return {
		"Sync",
		"Sinxronlash",
		"Синхронизация" };
	case Str::AvatarSyncEnabled: return {
		"Share photos I saved",
		"Saqlagan rasmlarimni ulashish",
		"Делиться сохранёнными фото" };
	case Str::AvatarSyncInfo: return {
		"When someone deletes a profile photo you had already seen, this device can share its copy so other people who are allowed to see that person can still open it. Turning this off keeps the photos on this device.",
		"Kimdir siz allaqachon ko'rgan profil rasmini o'chirsa, bu qurilma o'z nusxasini ulashishi mumkin — shunda o'sha odamni ko'rishga ruxsati bor boshqalar ham uni ocha oladi. O'chirsangiz, rasmlar shu qurilmada qoladi.",
		"Если кто-то удалит фото профиля, которое вы уже видели, это устройство может поделиться своей копией — тогда её смогут открыть и другие, кому разрешено видеть этого человека. Если выключить, фото останутся только на этом устройстве." };
	case Str::AvatarDeleteArchive: return {
		"Delete my archived photos",
		"Arxivdagi rasmlarimni o'chirish",
		"Удалить мои архивные фото" };
	case Str::AvatarDeleteArchiveInfo: return {
		"Removes every photo of you from the archive. New ones are archived again unless you choose \"Don't archive my photos\" above.",
		"Arxivdan sizga tegishli barcha rasmni olib tashlaydi. Yuqorida \"Rasmlarimni arxivlamang\" ni tanlamasangiz, yangilari yana arxivlanadi.",
		"Удаляет из архива все ваши фотографии. Новые будут архивироваться снова, если выше не выбрано «Не архивировать мои фото»." };
	case Str::AvatarDeleteArchiveConfirm: return {
		"Delete every archived photo of you?",
		"Sizga tegishli barcha arxiv rasmi o'chirilsinmi?",
		"Удалить все ваши архивные фото?" };
	case Str::AvatarArchiveDeleted: return {
		"Archived photos deleted",
		"Arxivdagi rasmlar o'chirildi",
		"Архивные фото удалены" };
	// Android's MainTabsReels and the SvipeReels* lines, verbatim.
	case Str::ReelsTitle: return { "Lavha", "Lavha", "Lavha" };
	case Str::ReelsLoadingFeed: return {
		"Loading feed…",
		"Lenta yuklanmoqda…",
		"Лента загружается…" };
	case Str::ReelsConnectFailed: return {
		"Couldn't reach Svipe. Trying again…",
		"Svipe'ga ulanib bo'lmadi. Qayta urinilmoqda…",
		"Не удалось связаться со Svipe. Пробуем ещё раз…" };
	case Str::ReelsNoInternet: return {
		"No internet. The feed will load as soon as you're back online…",
		"Internet yo'q. Ulanish qaytishi bilan lenta yuklanadi…",
		"Нет интернета. Лента загрузится, как только появится связь…" };
	case Str::ReelsLoadFailed: return {
		"Feed failed to load (%1)",
		"Lenta yuklanmadi (%1)",
		"Не удалось загрузить ленту (%1)" };
	case Str::ReelsEmpty: return {
		"No videos yet",
		"Hozircha video yo'q",
		"Пока нет видео" };
	case Str::ReelsSavedChannel: return {
		"Saved Lavha",
		"Saqlangan lavhalar",
		"Сохранённые Lavha" };
	case Str::ReelsSave: return { "Save", "Saqlash", "Сохранить" };
	case Str::ReelsShare: return { "Share", "Ulashish", "Поделиться" };
	case Str::ReelsGoToChannel: return {
		"Go to channel",
		"Kanalga o'tish",
		"Перейти на канал" };
	case Str::ReelsNotInterested: return {
		"Not interested",
		"Qiziq emas",
		"Не интересно" };
	case Str::ReelsLessLikeThis: return {
		"You'll see fewer videos like this",
		"Bunday videolar kamroq ko'rsatiladi",
		"Таких видео станет меньше" };
	case Str::ReelsBlockChannel: return {
		"Block channel",
		"Kanalni bloklash",
		"Заблокировать канал" };
	case Str::ReelsChannelBlocked: return {
		"Channel blocked",
		"Kanal bloklandi",
		"Канал заблокирован" };
	case Str::ReelsSubscribe: return { "Subscribe", "Obuna", "Подписаться" };
	case Str::ReelsSubscribed: return {
		"Subscribed ✓",
		"Obuna ✓",
		"Вы подписаны ✓" };
	case Str::ReelsActionUnavailable: return {
		"This post could not be loaded. Try again in a moment.",
		"Bu post yuklanmadi. Birozdan keyin qayta urining.",
		"Не удалось загрузить эту запись. Попробуйте через мгновение." };
	// Android's MainTabsVideo and SvipeRelatedVideos, verbatim.
	case Str::VideoTitle: return { "Video", "Video", "Видео" };
	case Str::RelatedVideos: return {
		"Related videos",
		"O'xshash videolar",
		"Похожие видео" };
	// Android's SvipeSearchVideos, SvipeRecentSearches, SvipeClearSearchHistory, verbatim.
	case Str::VideoSearch: return {
		"Search videos",
		"Videolarni qidirish",
		"Поиск видео" };
	case Str::VideoRecentSearches: return {
		"Recent searches",
		"So'nggi qidiruvlar",
		"Недавние запросы" };
	case Str::VideoClearSearchHistory: return {
		"Clear search history",
		"Qidiruv tarixini tozalash",
		"Очистить историю поиска" };
	case Str::BotContactsRequest: return {
		"**%1** requests access to your Telegram contacts — names, usernames and the phone numbers you can see. You will be able to revoke this access in the profile page of **%1**.",
		"**%1** Telegram kontaktlaringizga — ismlar, username va sizga ko'rinadigan telefon raqamlariga kirish ruxsatini so'ramoqda. Bu ruxsatni **%1** profil sahifasida bekor qilishingiz mumkin.",
		"**%1** запрашивает доступ к вашим контактам Telegram — именам, юзернеймам и номерам телефонов, которые вам видны. Вы сможете отозвать доступ на странице профиля **%1**." };
	case Str::BotContactsAllow: return {
		"Allow",
		"Ruxsat berish",
		"Разрешить" };
	case Str::BotContactsDecline: return {
		"Decline",
		"Rad etish",
		"Отклонить" };
	case Str::BotContactsGranted: return {
		"**%1** can now access your contacts.",
		"**%1** endi kontaktlaringizni ko'ra oladi.",
		"Теперь у **%1** есть доступ к вашим контактам." };
	case Str::BotContactsDenied: return {
		"**%1** has no access to your contacts. You can change this in the bot's profile.",
		"**%1** kontaktlaringizni ko'ra olmaydi. Buni bot profilida o'zgartirishingiz mumkin.",
		"У **%1** нет доступа к вашим контактам. Это можно изменить в профиле бота." };
	case Str::BotContactsPermission: return {
		"Contacts",
		"Kontaktlar",
		"Контакты" };
	// Telegram's own texts for these (Android: BotCantOpenAttachMenu*), with the
	// translations applied on translations.telegram.org.
	case Str::BotCantOpenAttachMenuUser: return {
		"This bot can't be opened in chats with users.",
		"Bu botni foydalanuvchilar bilan chatlarda ochish imkonsiz.",
		"Этого бота нельзя использовать в чатах с пользователями." };
	case Str::BotCantOpenAttachMenuBot: return {
		"This bot can't be opened in chats with bots.",
		"Bu botni botlar bilan chatlarda ochish imkonsiz.",
		"Этого бота нельзя использовать в чатах с ботами." };
	case Str::BotCantOpenAttachMenuGroup: return {
		"This bot can't be opened in groups.",
		"Bu botni guruhlarda ochish imkonsiz.",
		"Этого бота нельзя использовать в группах." };
	case Str::BotCantOpenAttachMenuChannel: return {
		"This bot can't be opened in channels.",
		"Bu botni kanallarda ochish imkonsiz.",
		"Этого бота нельзя использовать в каналах." };
	case Str::BotTab: return {
		"Bot tab",
		"Bot tabi",
		"Вкладка бота" };
	case Str::BotTabCurrent: return {
		"Tab on the channel profile",
		"Kanal profilidagi tab",
		"Вкладка в профиле канала" };
	case Str::BotTabActive: return {
		"“%1” from %2",
		"%2 botining “%1” tabi",
		"«%1» от %2" };
	case Str::BotTabPending: return {
		"Waiting for %1 to confirm",
		"%1 tasdiqlashi kutilmoqda",
		"Ожидает подтверждения от %1" };
	case Str::BotTabRefused: return {
		"%1 declined the request",
		"%1 so'rovni rad etdi",
		"%1 отклонил запрос" };
	case Str::BotTabNone: return {
		"No tab",
		"Tab yo'q",
		"Вкладки нет" };
	case Str::BotTabTitleHint: return {
		"Tab name",
		"Tab nomi",
		"Название вкладки" };
	case Str::BotTabRename: return {
		"Save name",
		"Nomni saqlash",
		"Сохранить название" };
	case Str::BotTabRemove: return {
		"Remove tab",
		"Tabni olib tashlash",
		"Убрать вкладку" };
	case Str::BotTabReplace: return {
		"Replace with another bot",
		"Boshqa botga almashtirish",
		"Заменить другим ботом" };
	case Str::BotTabAttach: return {
		"Add a bot's tab",
		"Bot tabini qo'shish",
		"Добавить вкладку бота" };
	case Str::BotTabUsernameHint: return {
		"Bot username, e.g. @shop_bot",
		"Bot username'i, masalan @shop_bot",
		"Имя бота, например @shop_bot" };
	case Str::BotTabSend: return {
		"Send request",
		"So'rov yuborish",
		"Отправить запрос" };
	case Str::BotTabInfo: return {
		"The bot must be registered with Svipe. It checks that you are an admin of this channel, then shows its tab on the channel profile in Svipe.",
		"Bot Svipe'da ro'yxatdan o'tgan bo'lishi kerak. U sizning shu kanal admini ekaningizni tekshiradi, so'ng Svipe'da kanal profilida o'z tabini ko'rsatadi.",
		"Бот должен быть зарегистрирован в Svipe. Он проверит, что вы администратор этого канала, и покажет свою вкладку в профиле канала в Svipe." };
	case Str::BotTabErrorNotRegistered: return {
		"This bot isn't registered with Svipe.",
		"Bu bot Svipe'da ro'yxatdan o'tmagan.",
		"Этот бот не зарегистрирован в Svipe." };
	case Str::BotTabErrorRefused: return {
		"This bot declined the request.",
		"Bu bot so'rovni rad etgan.",
		"Этот бот отклонил запрос." };
	case Str::BotTabErrorNotAllowed: return {
		"Only the admin who added the tab can do this.",
		"Buni faqat tabni qo'shgan admin qila oladi.",
		"Это может только администратор, который добавил вкладку." };
	case Str::BotTabErrorNoRename: return {
		"The bot doesn't allow renaming its tab.",
		"Bot o'z tabining nomini o'zgartirishga ruxsat bermagan.",
		"Бот не разрешает переименовывать свою вкладку." };
	case Str::BotTabReport: return {
		"Report this tab",
		"Tab ustidan shikoyat qilish",
		"Пожаловаться на вкладку" };
	case Str::BotTabReported: return {
		"Thank you, we'll look into it.",
		"Rahmat, ko'rib chiqamiz.",
		"Спасибо, мы проверим." };
	case Str::BotTabCurrentGroup: return {
		"Tab on the group profile",
		"Guruh profilidagi tab",
		"Вкладка в профиле группы" };
	case Str::BotTabInfoGroup: return {
		"The bot must be registered with Svipe. It checks that you are an admin of this group, then shows its tab on the group profile in Svipe.",
		"Bot Svipe'da ro'yxatdan o'tgan bo'lishi kerak. U sizning shu guruh admini ekaningizni tekshiradi, so'ng Svipe'da guruh profilida o'z tabini ko'rsatadi.",
		"Бот должен быть зарегистрирован в Svipe. Он проверит, что вы администратор этой группы, и покажет свою вкладку в профиле группы в Svipe." };
	case Str::BotTabCurrentSaved: return {
		"Tab in Saved Messages",
		"Saqlangan xabarlardagi tab",
		"Вкладка в Избранном" };
	case Str::BotTabInfoSaved: return {
		"The bot must be registered with Svipe. Only you will see its tab in Saved Messages in Svipe.",
		"Bot Svipe'da ro'yxatdan o'tgan bo'lishi kerak. Uning tabini Svipe'da Saqlangan xabarlarda faqat siz ko'rasiz.",
		"Бот должен быть зарегистрирован в Svipe. Его вкладку в Избранном в Svipe увидите только вы." };
	case Str::ProfileTabRequestPrivate: return {
		"%1 asks for a private tab: everyone who opens your profile will see it, and you will see it on the profiles of its other users. Each person sees only what concerns the two of you.",
		"%1 shaxsiy tab so'ramoqda: profilingizni ochgan hamma uni ko'radi, siz esa uni botning boshqa foydalanuvchilari profilida ko'rasiz. Har kim faqat ikkingizga tegishli narsani ko'radi.",
		"%1 просит личную вкладку: её увидят все, кто откроет ваш профиль, а вы будете видеть её в профилях других пользователей бота. Каждый видит только то, что касается вас двоих." };
	case Str::ProfileTabFullTextPrivate: return {
		"You can have up to %1 private bot tabs. Choose one to replace with %2.",
		"Ko'pi bilan %1 ta shaxsiy bot tabi bo'lishi mumkin. %2 qaysi birining o'rniga qo'yilishini tanlang.",
		"Личных вкладок ботов может быть не больше %1. Выберите, какую заменить на %2." };
	case Str::ProfileTabAddedPrivate: return {
		"%1 tab added. It is on your profile, and you'll see it on the profiles of its other users.",
		"%1 tabi qo'shildi. U profilingizda turadi, siz esa uni botning boshqa foydalanuvchilari profilida ko'rasiz.",
		"Вкладка %1 добавлена. Она в вашем профиле, а вы увидите её в профилях других пользователей бота." };
	case Str::ProfileTabRequest: return {
		"%1 asks to add a tab to your profile. People who open your profile in Svipe will see it.",
		"%1 profilingizga tab qo'shishni so'ramoqda. Profilingizni Svipe'da ochganlar uni ko'radi.",
		"%1 просит добавить вкладку в ваш профиль. Её увидят все, кто откроет ваш профиль в Svipe." };
	case Str::ProfileTabAdd: return {
		"Add to Profile",
		"Profilga qo'shish",
		"Добавить в профиль" };
	case Str::ProfileTabFullTitle: return {
		"Profile tabs are full",
		"Profil tablari to'lgan",
		"Вкладки профиля заполнены" };
	case Str::ProfileTabFullText: return {
		"Your profile can have up to %1 bot tabs. Choose one to replace with %2.",
		"Profilingizda ko'pi bilan %1 ta bot tabi bo'lishi mumkin. %2 qaysi birining o'rniga qo'yilsin, tanlang.",
		"В профиле может быть не больше %1 вкладок ботов. Выберите, какую заменить на %2." };
	case Str::ProfileTabReplace: return {
		"Replace",
		"Almashtirish",
		"Заменить" };
	case Str::ProfileTabAdded: return {
		"%1 tab added to your profile.",
		"%1 tabi profilingizga qo'shildi.",
		"Вкладка %1 добавлена в ваш профиль." };
	case Str::ProfileTabNotRegistered: return {
		"This bot can't add a tab to your profile.",
		"Bu bot profilingizga tab qo'sha olmaydi.",
		"Этот бот не может добавить вкладку в ваш профиль." };
	case Str::ProfileTabEveryone: return {
		"Shown to everyone",
		"Hammaga ko'rinadi",
		"Видна всем" };
	case Str::ProfileTabOnlyMe: return {
		"Shown only to me",
		"Faqat menga ko'rinadi",
		"Видна только мне" };
	case Str::ProfileTabRemove: return {
		"Remove from profile",
		"Profildan olib tashlash",
		"Убрать из профиля" };
	case Str::SttEngineSvipe: return {
		"Transcription by Svipe, free for everyone. Hold the button to switch.",
		"Ovozni matnga Svipe o'giradi, hamma uchun bepul. Almashtirish uchun tugmani bosib turing.",
		"Расшифровка от Svipe, бесплатно для всех. Чтобы переключить, зажмите кнопку." };
	case Str::SttEngineTelegram: return {
		"Transcription by Telegram. Hold the button to switch back.",
		"Ovozni matnga Telegram o'giradi. Qaytarish uchun tugmani bosib turing.",
		"Расшифровка от Telegram. Чтобы вернуть, зажмите кнопку." };
	case Str::SttFailed: return {
		"Couldn't transcribe this message. Please try again.",
		"Xabarni matnga o'girib bo'lmadi. Qaytadan urinib ko'ring.",
		"Не удалось расшифровать сообщение. Попробуйте ещё раз." };
	case Str::AvatarSettingsFailed: return {
		"Couldn't reach the server. Try again.",
		"Serverga ulanib bo'lmadi. Qayta urinib ko'ring.",
		"Не удалось связаться с сервером. Попробуйте ещё раз." };
	case Str::NumberHistory: return {
		"Number history",
		"Raqamlar tarixi",
		"История номеров" };
	case Str::NumberVisibility: return {
		"Who can see my history",
		"Tarixim kimga ko'rinadi",
		"Кому видна моя история" };
	case Str::NumberVisibilityOff: return {
		"Don't record my history",
		"Tariximni yozmang",
		"Не вести мою историю" };
	case Str::NumberSyncShare: return {
		"Share with other Svipe users",
		"Boshqa Svipe foydalanuvchilari bilan bo'lishish",
		"Делиться с другими пользователями Svipe" };
	case Str::NumberSyncShareInfo: return {
		"On by default, like Telegram's own privacy settings. It uploads the number changes this phone has seen — including other people's numbers — so that everyone gets the changes their own phone was not there for. What you can read back is limited to people whose number Telegram already shows you.",
		"Standart holatda yoqiq, Telegram'ning o'z sozlamalari kabi. Shu telefon ko'rgan raqam o'zgarishlari — jumladan boshqalarning raqamlari — yuklanadi va har kim o'z telefoni ko'rmagan o'zgarishlarni ola oladi. O'qish esa faqat Telegram sizga raqamini ko'rsatadigan odamlar bilan cheklangan.",
		"По умолчанию включено, как и настройки приватности в самом Telegram. Выгружаются замеченные этим телефоном смены номеров — включая чужие номера — чтобы каждый получил то, чего не застал сам. Читать можно только о тех, чей номер Telegram вам и так показывает." };
	case Str::OldProfilesTab: return {
		"Old profiles",
		"Eski profillar",
		"Старые профили" };
	case Str::OldNumbersTab: return {
		"Old numbers",
		"Eski raqamlar",
		"Старые номера" };
	case Str::ProfileImages: return {
		"Profile Images",
		"Profil rasmlari",
		"Фото профиля" };
	case Str::DeletedLabel: return {
		"Deleted",
		"O'chirilgan",
		"Удалено" };
	case Str::DirectSend: return {
		"Send via Svipe",
		"Svipe orqali yuborish",
		"Отправить через Svipe" };
	case Str::DirectMenuHint: return {
		"Sent via Svipe only — Telegram never saw this message.",
		"Bu xabar faqat Svipe orqali yuborilgan — Telegram uni ko'rmagan.",
		"Отправлено только через Svipe — Telegram это сообщение не видел." };
	case Str::DirectForwardOnlyPrivate: return {
		"Messages sent via Svipe can't be forwarded to bots or Saved Messages.",
		"Svipe orqali kelgan xabarlarni botlarga yoki Saqlangan xabarlarga uzatib bo'lmaydi.",
		"Сообщения через Svipe нельзя пересылать ботам или в Избранное." };
	case Str::DirectFileTooBig: return {
		"This file is too big to send via Svipe (up to 2 GB).",
		"Bu fayl Svipe orqali yuborish uchun juda katta (2 GB gacha).",
		"Файл слишком большой для отправки через Svipe (до 2 ГБ)." };
	case Str::DirectFileQuota: return {
		"You have reached today's Svipe upload limit. The file will be sent later.",
		"Siz bugungi Svipe yuklash chegarasiga yetdingiz. Fayl keyinroq yuboriladi.",
		"Вы достигли дневного лимита загрузки Svipe. Файл будет отправлен позже." };
	case Str::DirectFileMissing: return {
		"The file was not found on this computer, so it was not sent.",
		"Fayl bu kompyuterda topilmadi, shuning uchun yuborilmadi.",
		"Файл не найден на этом компьютере, поэтому не отправлен." };
	case Str::DirectFileCorrupt: return {
		"The file arrived damaged. Please try downloading it again.",
		"Fayl buzilgan holda keldi. Iltimos, uni qayta yuklab oling.",
		"Файл пришёл повреждённым. Пожалуйста, скачайте его ещё раз." };
	case Str::DirectFileDownloadFirst: return {
		"Downloading the file — please forward it once it is downloaded.",
		"Fayl yuklab olinmoqda — yuklab olingach, uni qayta uzating.",
		"Файл скачивается — перешлите его, когда загрузка завершится." };
	case Str::DirectSettingsTitle: return {
		"Svipe messages",
		"Svipe xabarlari",
		"Сообщения Svipe" };
	case Str::DirectApkOnly: return {
		"APK files only via Svipe",
		"APK fayllar faqat Svipe orqali",
		"APK-файлы только через Svipe" };
	case Str::DirectApkOnlyAbout: return {
		"Telegram may block accounts that send APK files. When this is on, APK files never go through Telegram: they are sent via Svipe, and where Svipe cannot deliver them (bots, Saved Messages) sending is blocked.",
		"Telegram APK fayl yuborgan akkauntlarni bloklashi mumkin. Bu yoqilganda APK fayllar hech qachon Telegram orqali ketmaydi: ular Svipe orqali yuboriladi, Svipe yetkaza olmaydigan joylarda (botlar, Saqlangan xabarlar) esa yuborilmaydi.",
		"Telegram может заблокировать аккаунт за отправку APK-файлов. Когда это включено, APK-файлы никогда не идут через Telegram: они отправляются через Svipe, а туда, куда Svipe не доставляет (боты, Избранное), отправка запрещена." };
	case Str::DirectApkBlocked: return {
		"APK files can only be sent via Svipe, and Svipe cannot deliver here (bots, Saved Messages, scheduled or edited messages). You can turn this off in Settings > Privacy and Security.",
		"APK fayllarni faqat Svipe orqali yuborish mumkin, Svipe esa bu yerga yetkaza olmaydi (botlar, Saqlangan xabarlar, rejalashtirilgan yoki tahrirlangan xabarlar). Buni Sozlamalar > Maxfiylik va xavfsizlik bo'limida o'chirishingiz mumkin.",
		"APK-файлы можно отправлять только через Svipe, а Svipe не может доставить их сюда (боты, Избранное, отложенные или изменённые сообщения). Это можно отключить в Настройках > Конфиденциальность." };
	case Str::DirectApkPreparing: return {
		"Downloading the APK — it will be sent via Svipe.",
		"APK yuklab olinmoqda — u Svipe orqali yuboriladi.",
		"APK скачивается — он будет отправлен через Svipe." };
	case Str::ShowInChat: return {
		"Show in chat",
		"Chatda ko'rsatish",
		"Показывать в чате" };
	case Str::RecentActionsEmpty: return {
		"No deleted or edited messages here yet",
		"Bu yerda hali o'chgan yoki tahrirlangan xabar yo'q",
		"Здесь пока нет удалённых или изменённых сообщений" };
	case Str::YouDeletedMessage: return {
		"You deleted this message:",
		"Siz bu xabarni o'chirdingiz:",
		"Вы удалили это сообщение:" };
	case Str::YouEditedMessage: return {
		"You edited this message:",
		"Siz bu xabarni tahrirladingiz:",
		"Вы изменили это сообщение:" };
	case Str::NotificationsBotsTitle: return {
		"Notifications for bots",
		"Botlar uchun bildirishnomalar",
		"Уведомления от ботов" };
	}
	Unexpected("Key in Svipe::Tr.");
}

enum class Language {
	English,
	Uzbek,
	Russian,
};

Language Current() {
	const auto &lang = Lang::GetInstance();
	const auto id = (lang.id() + u"|"_q + lang.baseId()).toLower();
	if (id.startsWith(u"uz"_q) || id.contains(u"|uz"_q)) {
		return Language::Uzbek;
	} else if (id.startsWith(u"ru"_q) || id.contains(u"|ru"_q)) {
		return Language::Russian;
	}
	return Language::English;
}

} // namespace

QString Tr(Str key) {
	const auto value = Lookup(key);
	switch (Current()) {
	case Language::Uzbek: return QString::fromUtf8(value.uz);
	case Language::Russian: return QString::fromUtf8(value.ru);
	case Language::English: break;
	}
	return QString::fromUtf8(value.en);
}

QString BotsExceptionsCount(int count) {
	const auto n = QString::number(count);
	switch (Current()) {
	case Language::Uzbek:
		return n + u" ta istisno"_q;
	case Language::Russian: {
		const auto mod10 = count % 10;
		const auto mod100 = count % 100;
		if (mod10 == 1 && mod100 != 11) {
			return n + QString::fromUtf8(" исключение");
		} else if (mod10 >= 2 && mod10 <= 4 && (mod100 < 12 || mod100 > 14)) {
			return n + QString::fromUtf8(" исключения");
		}
		return n + QString::fromUtf8(" исключений");
	}
	case Language::English: break;
	}
	return n + (count == 1 ? u" exception"_q : u" exceptions"_q);
}

QString ProfileImagesCount(int count) {
	const auto n = QString::number(count);
	switch (Current()) {
	case Language::Uzbek:
		return n + u" ta rasm"_q;
	case Language::Russian:
		return n + QString::fromUtf8(" фото"); // indeclinable
	case Language::English: break;
	}
	return n + (count == 1 ? u" image"_q : u" images"_q);
}

QString ProfileImagesButton(int count) {
	const auto n = QString::number(count);
	switch (Current()) {
	case Language::Uzbek:
		return n + u" ta profil rasmi"_q;
	case Language::Russian:
		return n + QString::fromUtf8(" фото профиля");
	case Language::English: break;
	}
	return n + (count == 1 ? u" profile image"_q : u" profile images"_q);
}

QString FloodWaitText(const QString &errorType) {
	auto digits = 0;
	while (digits < errorType.size()
		&& errorType[errorType.size() - 1 - digits].isDigit()) {
		++digits;
	}
	const auto seconds = errorType.right(digits).toLongLong();
	if (seconds <= 0) {
		return tr::lng_flood_error(tr::now);
	}
	const auto up = [&](int64 unit) { return int((seconds + unit - 1) / unit); };
	// Telegram's own plurals, so the count reads right in every language.
	const auto wait = (seconds < 60)
		? tr::lng_seconds(tr::now, lt_count, int(seconds))
		: (seconds < 3600)
		? tr::lng_minutes(tr::now, lt_count, up(60))
		: (seconds < 86400)
		? tr::lng_hours(tr::now, lt_count, up(3600))
		: tr::lng_days(tr::now, lt_count, up(86400));
	switch (Current()) {
	case Language::Uzbek:
		return u"Urinishlar juda ko'p. Keyingi urinishgacha: "_q + wait + '.';
	case Language::Russian:
		return QString::fromUtf8("Слишком много попыток. До следующей попытки: ")
			+ wait
			+ '.';
	case Language::English: break;
	}
	return u"Too many attempts. Try again in "_q + wait + '.';
}

rpl::producer<QString> TrValue(Str key) {
	return rpl::single(
		rpl::empty
	) | rpl::then(
		Lang::GetInstance().updated()
	) | rpl::map([=] {
		return Tr(key);
	});
}

} // namespace Svipe
