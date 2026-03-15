import "../styles/ContactCard.css";
import type {ContactObject} from '../types/Contact'

export default function ContactCard({contactID,
  name,
  email,
  phone,
  phoneType,
  contactType,
  dateAdded,
}: ContactObject) {
  return (
    <>
      <div className="ContactCard">
      <h3>{name}</h3>
        <p>Email: {email}</p>
        <p>Phone: [{phoneType}] {phone}</p>
      </div>
    </>
  );
}
