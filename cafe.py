
menu = {
    "cold coffee with ice cream": {"price": 120.00, "available": True},
    "hot kashmiri kawa": {"price": 90.00, "available": True},
    "kadai paneer": {"price": 450.00, "available": True},
    "garlic naan": {"price": 80.00, "available": True},
    "brownie with ice cream": {"price": 270.00, "available": False},
}


def display_menu():
    print("\n--- Menu ---")

    for dish, info in menu.items():
        status = "" if info["available"] else " (unavailable)"
        print(f"{dish.title():<30} ₹{info['price']:.2f}{status}")

    print("------------\n")


def get_quantity(item_name):
    while True:
        qty_input = input(
            f"Enter quantity for {item_name}: "
        ).strip()

        if qty_input.isdigit() and int(qty_input) > 0:
            return int(qty_input)

        print(
            "Invalid quantity. "
            "Please enter a positive whole number."
        )


def write_order():
    order = []

    while True:
        item = input(
            "Enter menu item (or 'done' to finish): "
        ).strip().lower()

        if item == "done":
            break

        if item not in menu:
            print("Sorry, that item isn't on the menu. Try again.")
            continue

        if not menu[item]["available"]:
            print(
                f"Sorry, {item} is currently unavailable. "
                "Try another item."
            )
            continue

        quantity = get_quantity(item)

        price = menu[item]["price"]
        subtotal = price * quantity

        order.append((item, quantity, subtotal))

    return order


def display_receipt(customer_name, order):
    if not order:
        print(f"\nCustomer {customer_name} did not order anything.")
        return

    print(f"\n--- Receipt for {customer_name} ---")

    total_cost = 0.0

    for item, quantity, subtotal in order:
        print(
            f"{quantity} x {item.title():<30} "
            f"= ₹{subtotal:.2f}"
        )

        total_cost += subtotal

    print("-----------------------------")
    print(f"Total cost: ₹{total_cost:.2f}\n")

    items_summary = ", ".join(
        f"{qty} of {name}"
        for name, qty, _ in order
    )

    print(
        f"Customer {customer_name} is buying "
        f"{items_summary}. "
        f"Total cost: ₹{total_cost:.2f}"
    )


def main():
    print("Welcome to the Cafe Order System!")

    display_menu()

    customer_name = input(
        "Enter customer name: "
    ).strip()

    while not customer_name:
        customer_name = input(
            "Name cannot be empty. Enter customer name: "
        ).strip()

    order = write_order()

    display_receipt(customer_name, order)


if __name__ == "__main__":
    main()
